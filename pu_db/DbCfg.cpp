#include "DbCfg.h"
#include <mutex>
#include "CKingBaseDb.h"
#include "CMySqlDB.h"   
#include "CDaMengDB.h"  

//DbCfg* DbCfg::p_DbCfg = nullptr;

//DB_TYPE DbCfg::m_dbType = DB_TYPE::TYPE_MYSQL_DB;

// DbCfg* DbCfg::GetInstance()
//{
//     static std::once_flag flag;
//     
//     std::call_once(flag, []() {
//         p_DbCfg = new DbCfg();
//         });
//     return p_DbCfg;
//}
//
// void DbCfg::DeleteInstance()
// {
//     if (p_DbCfg)
//     {
//         delete p_DbCfg;
//         p_DbCfg = nullptr;
//     }
// }

 DbCfg::DbCfg(const DBCONFIG& dbCfg)
 {
     _start_time = clock();

     m_ip = dbCfg.ip;
     m_port = dbCfg.port;
     m_username = dbCfg.username;
     m_password = dbCfg.password;
     m_db = dbCfg.dbname;

     _initSize = (dbCfg.initSize >= 0) ? dbCfg.initSize : 1;
     _maxSize = (dbCfg.maxSize >= dbCfg.initSize) ? dbCfg.maxSize : 20;
     _maxIdleTime = (dbCfg.maxIdleTime > 0 )? dbCfg.maxIdleTime :300;
     _connectionTimeout = (dbCfg.connectionTimeout > 0) ? dbCfg.connectionTimeout : 10;

     m_dbType = dbCfg.dbType;    
 }

 DbCfg::~DbCfg()
 {
     // 1. 设置停止标志
     _stop = true;

     // 2. 通知所有等待的线程立即唤醒
     _cv.notify_all();

     // 3. 等待线程结束（不持有任何锁）
     if (_producer.joinable())
     {
         _producer.join();
     }
     if (_scanner.joinable())
     {
         _scanner.join();
     }

     // 4. 线程已结束，安全清理资源
     {
         std::lock_guard<std::mutex> lk(_queueMutex);
         while (!_connectionQueue.empty()) {
             auto* p = _connectionQueue.front();
             _connectionQueue.pop();
             delete p;
         }
         _connectionCnt = 0;
     }

     // 5. 清理配置
     m_ip = "";
     m_port = 0;
     m_username = "";
     m_password = "";
     m_db = "";
     _start_time = 0;

     
 }

 void DbCfg::SetDbType(int type)
 {
     std::string logINF = "The database type has been changed to ", strDbTypeName = "";

     m_dbType = IntegerToDB_Type(type, strDbTypeName);


     logINF += strDbTypeName;

     global_logger->info(logINF);

     return;
 }

 void DbCfg::SetDbType(DB_TYPE type)
 {
    std::string logINF = "The database type has been changed to ", strDbTypeName = "";

    m_dbType = type; 

    IntegerToDB_Type(type, strDbTypeName);

    logINF += strDbTypeName;

    global_logger->info(logINF);

    return;
 }

 int DbCfg::DB_TypeToInteger(DB_TYPE status) {
     switch (status) {
     case DB_TYPE::TYPE_MYSQL_DB:   return 0;
     case DB_TYPE::TYPE_SQLITE_DB:  return 1;
     case DB_TYPE::TYPE_KING_BASE_DB:  return 2;
	 case DB_TYPE::TYPE_DAMENG_DB:  return 3;
	 case DB_TYPE::TYPE_ORACLE_DB:  return 4;
	 case DB_TYPE::TYPE_POSTGRESQL_DB:  return 5;
	 case DB_TYPE::TYPE_SQLSERVER_DB:  return 6;
	 case DB_TYPE::TYPE_MONGODB_DB:  return 7;
	 case DB_TYPE::TYPE_HIGHGODB_DB:  return 8;
     default:               return 0; // 默认值
     }
 }

 int DbCfg::GetDbIntegerType() 
 { 
     return  DB_TypeToInteger(m_dbType);
 }

 DB_TYPE DbCfg::IntegerToDB_Type(int status, std::string& DBTypeName)
 {
     DB_TYPE resDbType = DB_TYPE::TYPE_MYSQL_DB;

     switch (status)
     {
     case 0:
         resDbType = DB_TYPE::TYPE_MYSQL_DB;
         DBTypeName = "MYSQL";
         break;
     case 1:
         resDbType = DB_TYPE::TYPE_SQLITE_DB;
         DBTypeName = "SQLITE";
         break;
     case 2:
         resDbType = DB_TYPE::TYPE_KING_BASE_DB;
         DBTypeName = "KING BASE";
         break;
	 case 3:
		 resDbType = DB_TYPE::TYPE_DAMENG_DB;
		 DBTypeName = "DAMENG DB";
		 break;
	 case 4:
		 resDbType = DB_TYPE::TYPE_ORACLE_DB;
		 DBTypeName = "ORACLE";
		 break;
	 case 5:
		 resDbType = DB_TYPE::TYPE_POSTGRESQL_DB;
		 DBTypeName = "POSTGRESQL";
		 break;
	 case 6:
		 resDbType = DB_TYPE::TYPE_SQLSERVER_DB;
		 DBTypeName = "SQLSERVER";
		 break;
	 case 7:
		 resDbType = DB_TYPE::TYPE_MONGODB_DB;
		 DBTypeName = "MONGODB";
		 break;
	 case 8:
		 resDbType = DB_TYPE::TYPE_HIGHGODB_DB;
		 DBTypeName = "HIGHGODB";
		 break;
     default:
         resDbType = DB_TYPE::TYPE_MYSQL_DB;
         DBTypeName = "MYSQL";
		 break;
     }
     return resDbType;
 }



 int DbCfg::InitConnectionPool()
 {

     for (int i = 0; i < _initSize; ++i)
     {
         InterfaceDBClass* P_DBClass = createSingleConnection();

         if (P_DBClass)
         {
             _connectionQueue.push(P_DBClass);
             _connectionCnt++;
         }
         else
         {
             continue;
         }
     }

     //启动一个新的线程，作为连接的生产者
     _producer =  std::thread(std::bind(&DbCfg::produceConnectionTask, this));
     //produce.detach();

     //启动一个新的定时线程，扫描超过maxIdleTime时间的空闲连接，进行多余的连接回收
     _scanner = std::thread(std::bind(&DbCfg::scannerConnectionTask, this));
     //scanner.detach();

     return _connectionCnt;
 }

 bool DbCfg::TestConnection()
 {
	 bool res = false;
     InterfaceDBClass* P_DBClass = createSingleConnection();

     if (P_DBClass)
     {
         res = P_DBClass->TestDbConnect();
		 delete P_DBClass;
		 P_DBClass = nullptr;
     }

	 return res;
 }

 int DbCfg::FreeConnectionPool()
 {
     //关闭线程
     _stop = true;
     _cv.notify_all();               
     if (_producer.joinable()) _producer.join();
     if (_scanner.joinable()) _scanner.join();

     unique_lock<mutex> lock(_queueMutex);
     //清空队列
     while (!_connectionQueue.empty())
     {
		 InterfaceDBClass* p_objDbinterfaace = _connectionQueue.front();
         _connectionQueue.pop();
         _connectionCnt--;
         delete p_objDbinterfaace; //调用~Connection()释放连接
     }
     return 0;
 }



 InterfaceDBClass* DbCfg::createSingleConnection()
 {
     InterfaceDBClass* P_DBClass = nullptr;
     bool linkOK = false;
     // 创建数据库连接
     switch (m_dbType) {
     case DB_TYPE::TYPE_MYSQL_DB:
     {
         P_DBClass = new CMySqlDB();
         P_DBClass->SetDbCurrentType(TYPE_MYSQL_DB);
         linkOK = P_DBClass->InitDB(m_ip, m_port, m_username, m_password, m_db);
         if (linkOK) P_DBClass->refreshAliveTime();
         break;
     }
     case DB_TYPE::TYPE_SQLITE_DB: {
         break;
     }
     case DB_TYPE::TYPE_KING_BASE_DB: {
         P_DBClass = new CKingBaseDb();
         P_DBClass->SetDbCurrentType(TYPE_KING_BASE_DB);
         linkOK = P_DBClass->InitDB(m_ip, m_port, m_username, m_password, m_db);
         if (linkOK) P_DBClass->refreshAliveTime();
         break;
     }
     case DB_TYPE::TYPE_DAMENG_DB: {
         P_DBClass = new CDaMengDB();
         P_DBClass->SetDbCurrentType(TYPE_DAMENG_DB);
         linkOK = P_DBClass->InitDB(m_ip, m_port, m_username, m_password, m_db);
         if (linkOK) P_DBClass->refreshAliveTime();
         break;
     }
     case DB_TYPE::TYPE_ORACLE_DB: {
         break;
     }
     case DB_TYPE::TYPE_POSTGRESQL_DB: {
         break;
     }
     case DB_TYPE::TYPE_SQLSERVER_DB: {
         break;
     }
     case DB_TYPE::TYPE_MONGODB_DB: {
         break;
     }
     case DB_TYPE::TYPE_HIGHGODB_DB: {
         break;
     }
     default: {
         P_DBClass = new CMySqlDB();
         P_DBClass->SetDbCurrentType(TYPE_MYSQL_DB);
         linkOK = P_DBClass->InitDB(m_ip, m_port, m_username, m_password, m_db);
         if (linkOK) P_DBClass->refreshAliveTime();
         break;
     }
     }

     if (P_DBClass && linkOK)
     {
         return P_DBClass;
     }
     else if (P_DBClass && !linkOK)
     {
         delete P_DBClass;
         P_DBClass = nullptr;
     }
    
     return P_DBClass;
 }

 shared_ptr<InterfaceDBClass> DbCfg::getConnection()
 {
     /*if (_queueMutex.try_lock())
     {
         _queueMutex.unlock();
     }*/
     unique_lock<mutex> lock(_queueMutex);
     
     while (_connectionQueue.empty()) {
         if (std::cv_status::timeout == _cv.wait_for(lock, std::chrono::milliseconds(_connectionTimeout * 1000))) {
             if (_connectionQueue.empty()) {
                 global_logger->info("获取空闲连接超时，获取连接失败");
                 return nullptr;
             }
         }
     }
     

     int capturedType = m_dbType; // 借出时的类型快照

     shared_ptr<InterfaceDBClass> sp(_connectionQueue.front(),
         [&, capturedType](InterfaceDBClass* pcon) {
             unique_lock<mutex> lock(_queueMutex);

             // 任一条件成立都视为“不可回收为当前池的空闲连接”
             const bool typeChangedSinceBorrow = (capturedType != m_dbType);
             const bool connBelongsToOldType = (pcon->GetDbCurrentType() != m_dbType);

             if (typeChangedSinceBorrow || connBelongsToOldType) {
                 delete pcon;           
                 _connectionCnt--;       
                 _cv.notify_all();
                 return;
             }

             // 正常回收
             pcon->refreshAliveTime();
             _connectionQueue.push(pcon);
             _cv.notify_all();
         });

     _connectionQueue.pop();
    
     //消费完连接以后通知生产者线程检查一下，如果队列为空了，赶紧生产连接
     _cv.notify_all();
     return sp;
 }

 //运行在独立的线程中，专门负责生产新连接
 void DbCfg::produceConnectionTask() {
     while (!_stop) {
         unique_lock<mutex> lock(_queueMutex);

         // 等待队列为空且连接数未达上限，或收到停止信号
         _cv.wait(lock, [&] {
             return _stop || (_connectionQueue.empty() && _connectionCnt < _maxSize);
             });

         // 检查停止标志
         if (_stop) break;

         // 再次检查条件（防止虚假唤醒）
         if (!_connectionQueue.empty() || _connectionCnt >= _maxSize) {
             continue;
         }

         // 释放锁进行连接创建（耗时操作）
         lock.unlock();

         //std::cout << "生产新的连接，当前连接数: " << _connectionCnt << std::endl;
        
         InterfaceDBClass* P_DBClass = createSingleConnection();

         // 重新获取锁，检查停止状态并添加连接
         lock.lock();
         if (_stop) {
             // 线程要停止，清理资源
             if (P_DBClass) {
                 delete P_DBClass;
                 P_DBClass = nullptr;
             }
             break;
         }

         // 添加成功创建的连接到队列
         if (P_DBClass) {
             _connectionQueue.push(P_DBClass);
             _connectionCnt++;
             _cv.notify_all(); // 通知消费者有新连接可用
         }
         else {
             // 连接创建失败，清理资源
             if (P_DBClass) {
                 delete P_DBClass;
                 P_DBClass = nullptr;
             }
         }
         lock.unlock();
     }
     //std::cout << "生产线程结束" << endl;
 }

 //扫描超过maxIdleTime时间的空闲连接，进行多余的连接回收
 void DbCfg::scannerConnectionTask() {
     // 使用更小的睡眠间隔以便快速响应停止信号
     const int checkIntervalSeconds = (std::min)(_maxIdleTime, 5); // 最多5秒检查一次

     while (!_stop) {
         // 分段睡眠，每段检查停止标志
         int remainingSleep = _maxIdleTime;
         while (remainingSleep > 0 && !_stop) {
             int sleepTime = (std::min)(remainingSleep, checkIntervalSeconds);
             std::this_thread::sleep_for(std::chrono::seconds(sleepTime));
             remainingSleep -= sleepTime;
         }

         // 检查停止标志
         if (_stop) break;

         // 扫描整个队列，释放多余的连接
         {
             unique_lock<mutex> lock(_queueMutex);
             while (_connectionCnt > _initSize && !_connectionQueue.empty() && !_stop) {
                 InterfaceDBClass* p_objDbinterface = _connectionQueue.front();

                 // 检查连接是否应该被移除
                 bool shouldRemove = false;
                 if (p_objDbinterface->getAliveTime() > (_maxIdleTime * 1000)) {
                     shouldRemove = true; // 超时连接
                 }
                 else if (p_objDbinterface->GetDbCurrentType() != m_dbType) {
                     shouldRemove = true; // 类型不匹配的连接
                 }

                 if (shouldRemove) {
                     _connectionQueue.pop();
                     _connectionCnt--;
                     delete p_objDbinterface;
                 }
                 else {
                     break; // 队头的连接没有超过_maxIdleTime，其它连接肯定没有
                 }
             }
         } // 释放锁
     }

     //std::cout << "扫描线程结束" << endl;
 }

 int  DbCfg::UpdateDbConfigAndRebuildConnectionPool(const DBCONFIG& dbCfg)
 {
     
     m_ip = dbCfg.ip;
     m_port = dbCfg.port;
     m_username = dbCfg.username;
     m_password = dbCfg.password;
     m_db = dbCfg.dbname;

     _initSize = (dbCfg.initSize >= 0) ? dbCfg.initSize : 5;
     _maxSize = (dbCfg.maxSize > dbCfg.initSize) ? dbCfg.maxSize : 20;
     _maxIdleTime = (dbCfg.maxIdleTime > 0) ? dbCfg.maxIdleTime : 300;
     _connectionTimeout = (dbCfg.connectionTimeout > 0) ? dbCfg.connectionTimeout : 10;

     SetDbType(dbCfg.dbType);

     int success  = ReConfigConnectionPool(60);

     if (success == _initSize)
     {
         global_logger->info("Pool Has Reconstructed Successfully");
     }
     else if (success > 0 && success < _initSize)
     {
         std::ostringstream strBuf("");
         strBuf << "Successful Number：" << success << ",Failed Number:" << _initSize - success;
         global_logger->info(strBuf.str());
     }
     else if(success == -1)
     {
         global_logger->info("All Failed");
     }
     return success;
 }
 

 int DbCfg::ReConfigConnectionPool(int waitTimeoutMs = 60)
 {
     unique_lock<mutex> lock(_queueMutex);

     global_logger->info("Begin To Reconstruct Connection Pool，Waiting For All Connections To Be Returned!");

     // 等待所有借出的连接归还：队列大小等于已创建连接数
     if (waitTimeoutMs < 0) {
         _cv.wait(lock, [&]() { return _connectionCnt == static_cast<int>(_connectionQueue.size()); });
     }
     else {
         auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(waitTimeoutMs * 1000);
         while (_connectionCnt != static_cast<int>(_connectionQueue.size())) {
             if (_cv.wait_until(lock, deadline) == std::cv_status::timeout) {
                 global_logger->info("Rebuilding Timeout，Some Connections Have Not Been Returned，Give Up Reconstructing");
                 return -1;
             }
         }
     }

     global_logger->info("Begin To Clear Existing Connections...");

     // 清空现有空闲连接
     while (!_connectionQueue.empty()) {
         InterfaceDBClass* p = _connectionQueue.front();
         _connectionQueue.pop();
         delete p;
     }
     _connectionCnt = 0;

     global_logger->info("Begin To Reconfig New Connections");

     // 按现有配置重建连接，创建过程不持锁以提高性能
     std::vector<InterfaceDBClass*> newConnections;
     newConnections.reserve(_initSize);

     // 释放锁进行连接创建（耗时操作）
     lock.unlock();

     // 创建新连接
     for (int i = 0; i < _initSize; ++i)
     {
         InterfaceDBClass* P_DBClass = createSingleConnection();

         if (P_DBClass)
         {
             P_DBClass->refreshAliveTime();
             newConnections.push_back(P_DBClass);
         }
         else
         {
             // 连接创建失败，清理资源
             if (P_DBClass) {
                 delete P_DBClass;
                 P_DBClass = nullptr;
             }
             global_logger->info("The " + std::to_string(i + 1) + " Connection Is ReConstructing Unsuccessfully");
         }
     }

     // 重新获取锁，将创建成功的连接加入队列
     lock.lock();

     for (auto* conn : newConnections) {
         _connectionQueue.push(conn);
         _connectionCnt++;
     }

     global_logger->info("Connection Pool Reconstruction Completed，Created " + std::to_string(newConnections.size()) + " Connections");

     // 通知等待连接的线程
     _cv.notify_all();

     return _connectionCnt;
 }
