# 
# 测试代码
# 测试db_connection_pool

print("正在导入模块...")
try:
    from data_source.db_manager import DbConfigInf, ConnectionPool
    print("模块导入成功")
except Exception as e:
    print(f"模块导入失败: {e}")
    import traceback
    traceback.print_exc()
    exit(1)



def get_sql_from_file(file_path:str)->str:
    """
    从文件中读取SQL语句
    @param:file_path:SQL文件路径
    @return:返回SQL语句字符串
    """
    sql_str = ""
    try:
        with open(file_path,mode="r",encoding="utf-8") as f:
            sql_str = f.read()
    except Exception as e:
        raise e  
    finally:
        return sql_str
def testMysql():
    cfg = DbConfigInf() 
    cfg.ip = "10.0.18.80"
    cfg.port = 3306
    cfg.username = "root"
    cfg.password = "123456"
    cfg.dbname = "spdb"

    try:
       pool = ConnectionPool(cfg)
    except Exception as e:
        print(e)
        pool = None
    finally:
        
        handle = pool.GetConnection()
        if handle is None:
            print("connect db failed")
            return
        sql = get_sql_from_file("./sq_mysql.sql")
        if sql == "":
            print("read sql file failed")
            return
        res = pool.QueryMultipleSQL(handle,sql)
        
        for table in res:
            print(f"table:{table}")
            for row in res[table]:
                print(row)
        pool.FreeConnection(handle)
        #time.sleep(10)

        
    return

def testKingBase():
    cfg = DbConfigInf() 
    cfg.ip = "10.0.18.80"
    cfg.port = 54321
    cfg.username = "system"
    cfg.password = "123456"
    cfg.dbname = "spdb"
    cfg.dbType = 2

    try:
       pool = ConnectionPool(cfg)
    except Exception as e:
        print(e)
        pool = None
    finally:
        
        handle = pool.GetConnection()
        if handle is None:
            print("connect db failed")
            return
        sql = get_sql_from_file("./sq_kingbase.sql")
        if sql == "":
            print("read sql file failed")
            return
        #res = pool.QuerySingleSQL(handle,sql)
        res = pool.QueryMultipleSQL(handle,sql)
        
        for row in res:
            print(row) 
        pool.FreeConnection(handle)
        #time.sleep(10)
        
    return

def testDaMeng():
    cfg = DbConfigInf() 
    #cfg.ip = "192.168.149.129"
    cfg.ip = "10.0.18.80"
    cfg.port = 5236
    cfg.username = "sysdba"
    cfg.password = "Lyz1234!"
    cfg.dbname = ""
    cfg.dbType = 3

    try:
       pool = ConnectionPool(cfg)
    except Exception as e:
        print(e)
        pool = None
    finally:
        
        handle = pool.GetConnection()
        if handle is None:
            print("connect db failed")
            return
        sql = get_sql_from_file("./sq_dameng.sql")
        print(f"sql:{sql}")
        #sql = "INSERT INTO DMHR.JOB (JOB_ID,JOB_TITLE) VALUES(100,'工程师')"
        if sql == "":
            print("read sql file failed")
            return
        #pool.ExeSQL(handle,sql)
        res = pool.QuerySingleSQL(handle,sql)
        for row in res:
            print(row)

        # res = pool.QueryMultipleSQL(handle,sql)
        
        # for table in res:
        #     print(f"table:{table}")
        #     for row in res[table]:
        #         print(row)
        pool.FreeConnection(handle)
        #time.sleep(15)
        print(pool.GetConnectionPoolAlivedTime())

        #time.sleep(10)
        
    return
if __name__ == "__main__":
    print("程序开始执行...")
    
    try:
        # print("----mysql-----")
        # testMysql()
       

        # print("----kingbase-----")
        # testKingBase()
        
        print("----dameng-----")
        testDaMeng()
        print("程序执行完成")
    except Exception as e:
        print(f"程序执行过程中出现错误: {e}")
        import traceback
        traceback.print_exc()
   
    