from . import pu_db as pd # type:ignore
from datetime import datetime
from typing import Dict, Any

class DbConfigInf:
    def __init__(self):
        self.ip: str = ""
        self.port: int = 0
        self.username: str = ""
        self.password: str = ""
        self.dbname: str = ""
        self.dbType: int = 0  # 0:mysql, 1:sqlite, 2:kingbase, 3:dameng 4:oracle 5:postgresql 6:sqlserver 7:mongodb 8:highgo 目前支持0,2,3
        self.initSize: int = 5    #初始连接量 
        self.maxSize: int = 20    #最大连接量
        self.maxIdleTime: int = 300  #最大空闲时间  秒  
        self.connectionTimeout: int = 60 #连接超时时间 秒
        

    def __assign_to_db_config__(self):
        """
        将DbConfigInf的信息赋值给pyd可用的DBCONFIG结构
        @return:DBCONFIG结构体
        """
        try:
            db_config_info = pd.DBCONFIG()
            if(self.ip.__len__() > 1):
                db_config_info.ip = self.ip  
            else:
                raise Exception("IP无效")
            if(self.port > 0):
                db_config_info.port = self.port
            else:
                raise Exception("Port无效")
            if(self.username.__len__() > 0):
                db_config_info.username = self.username
            else:
                raise Exception("用户名为空")
            if (self.password.__len__() > 0):
                db_config_info.password = self.password
            else:
                raise Exception("密码为空")
            if(self.dbname.__len__() >= 0):
                db_config_info.dbname = self.dbname
            else:
                raise Exception("数据库名为空")
            
            db_config_info.dbType = db_config_info.IntegerToDB_Type(self.dbType)

            db_config_info.initSize = self.initSize
            db_config_info.maxSize = self.maxSize
            db_config_info.maxIdleTime = self.maxIdleTime
            db_config_info.connectionTimeout = self.connectionTimeout
        except:
            raise Exception("数据库配置参数错误")
        finally:
            return db_config_info
        


class ConnectionPool:
    def __init__(self,db_config:DbConfigInf):
        self.__start_time = ""  #连接池的创建时间,而非本对象的创建时间，仅在调用CreateContext时刷新
        self.__last_use_time = ""  #所创建的连接池的最后使用时间,而非本对象的最后使用时间,每次获取连接、释放连接时刷新
        try:
            self.DB_CONFIG = db_config.__assign_to_db_config__()
            self.context  = pd.DBPool_CreateContext(self.DB_CONFIG)
            if self.context is None:
                raise Exception("创建连接池失败,请检查配置信息并调用ReConfigConnectionPool")
            self.__refresh_start_time()
        except Exception as e:
            raise e

    def __del__(self):
        """
        析构函数
        @return:无
        """
        try:
            print("最后使用时间：",self.get_last_use_time())
            print("存活时间：",self.get_alive_time())

            if self.context is not None:
                pd.DBPool_DestroyContext(self.context)
            self.__last_use_time = "" 
            self.__start_time = ""
        except Exception as e:
            raise e

    def get_start_time(self):
        """
        获取连接池的创建时间
        @return:创建时间
        """
        return self.__start_time
    
    def __refresh_start_time(self):
        """
        刷新连接池的创建时间
        @return:无
        """
        self.__start_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        
    def get_alive_time(self):
        """
        获取连接池的存活时间
        @return:存活时间（格式化的时长字符串）
        """
        if self.__start_time == "":
            return "00:00:00"
        try:
            start_datetime = datetime.strptime(self.__start_time, "%Y-%m-%d %H:%M:%S")
            current_datetime = datetime.now()
            time_diff = current_datetime - start_datetime
            
            # 获取总秒数
            total_seconds = int(time_diff.total_seconds())
            
            # 计算天、小时、分钟、秒
            days = total_seconds // 86400
            hours = (total_seconds % 86400) // 3600
            minutes = (total_seconds % 3600) // 60
            seconds = total_seconds % 60
            
            # 格式化输出
            if days > 0:
                return f"{days}天 {hours:02d}:{minutes:02d}:{seconds:02d}"
            else:
                return f"{hours:02d}:{minutes:02d}:{seconds:02d}"
        except:
            return "00:00:00"
    

    def get_last_use_time(self):
        """
        获取连接池的最后使用时间
        @return:最后使用时间
        """
        return self.__last_use_time
    def __refresh_last_use_time(self):
        """
        刷新连接池的最后使用时间
        @return:无
        """
        self.__last_use_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

    def CheckConnectionPoolState(self)->bool:
        """
        检测连接池状态
        @param:要检测的连接池
        @return:True:连接池可用 False:连接池不可用
        """
        try:
            state = pd.DBPool_TestConnection(self.DB_CONFIG)
        except Exception as e:
            raise e
        finally:
            return state


    # def CreateContext(self):
    #     """
    #     创建连接池
    #     @return:成功返回一块可使用的context，失败返回NULL
    #     """
    #     try:
    #         CTX = pd.DBPool_CreateContext(self.DB_CONFIG)
    #         if CTX is None:
    #             raise Exception("创建连接池失败")
    #         self.__refresh_start_time()
    #     except Exception as e:
    #         raise e
    #     finally:
    #         return CTX
    
    def ReConfigConnectionPool(self,new_db_config:DbConfigInf):
        """
        根据配置信息重建连接池
        @param:要修改的连接池
        @param:新的配置信息
        @return:成功返回一块可使用的context，失败返回NULL
        """
        try:
            new_db_info = new_db_config.__assign_to_db_config__()
            self.context = pd.DbPool_ReConfigConnectionPool(self,self.context,new_db_info)
            if self.context is None:
                    raise Exception("重建连接池失败")
            self.__refresh_start_time()
        except Exception as e:
            raise e
        finally:
            return self.context

    # def DestroyContext(self):
    #     """
    #     销毁连接池
    #     @param:要销毁的连接池
    #     @return:无
    #     """
    #     try:
    #         print("最后使用时间：",self.get_last_use_time())
    #         print("存活时间：",self.get_alive_time())

    #         pd.DBPool_DestroyContext(self.context)
    #         self.__last_use_time = "" 
    #         self.__start_time = ""
    #     except Exception as e:
    #         raise e
    #     finally:
    #         return None

    def GetConnection(self):
        """
        获取一个连接句柄
        @param:连接所属的连接池
        @return:成功返回可用的连接句柄，失败返回null
        """
        try:
            handle = pd.DBPool_GetConnection(self.context)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return handle

    def FreeConnection(self,handle):
        """
        归还获取的连接句柄
        @param:要归还的连接句柄
        @return:无
        """
        try:
            pd.DBPool_FreeConnection(handle)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return None

    def ExeSQL(self,handle,sql:str):
        """
        执行SQL语句
        @param:执行SQL句柄
        @param:要执行的SQL语句
        @return:无
        """
        try:
            res = pd.DBPool_ExeSQL(handle,sql)
            self.__refresh_last_use_time()
            return res
        except Exception as e:
            raise e
        finally:
            return res

    def QuerySingleSQL(self,handle,sql:str)->list[Dict[str,Any]]:
        """
        执行一个返回结果的查询SQL语句
        @param:执行SQL句柄
        @param:要执行的单条SQL语句
        @return:查询集合，一个包含字典的列表
        """
        try:
            res = pd.DBPool_QuerySingleSQL(handle,sql)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return res
    
    def QueryMultipleSQL(self,handle,sql:str)->Dict[str,list[Dict[str,Any]]]:
        """
        执行多个返回结果的查询SQL语句
        @param:执行SQL句柄
        @param:要执行的SQL语句
        @return:查询集合，一个字典的列表的字典
        """
        try:
            res = pd.DBPool_QueryMultipleSQL(handle,sql)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return res
    
    def GetTableINF(self,handle,table_name:str):
        """
        获取表信息
        @param:链接句柄
        @param:要查询的表名
        @return:查询集合，一个包含字典的列表
        """
        try:
            res = pd.DBPool_GetTableINF(handle,table_name)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return res
        

    def GetTableDDLInf(self,handle,db_name:str,schema:str,table:str):
        """
        获取表的DDL
        @param:连接句柄
        @param:数据库名
        @param:模式名
        @param:表名
        @return:查询集合，一个包含字典的列表
        """
        try:
            res = pd.DBPool_GetTableDDLInf(handle,db_name,schema,table)
            self.__refresh_last_use_time()
        except Exception as e:
            raise e
        finally:
            return res
    def GetConnectionPoolAlivedTime(self):
        """
        获取连接池的存活时间
        @param:连接所属的连接池
        @return:毫秒，存活时间（格式化的时长字符串）
        """
        try:
            numTime = pd.DPPool_GetConnectionPoolAlivedTime(self.context)
            if numTime == -1:
                return "00:00:00"
            total_seconds = numTime // 1000

            days = total_seconds // 86400
            hours = (total_seconds % 86400) // 3600
            minutes = (total_seconds % 3600) // 60
            seconds = total_seconds % 60
            self.__refresh_last_use_time()
            # 格式化输出
            if days > 0:
                strTime =  f"{days}天 {hours:02d}:{minutes:02d}:{seconds:02d}"
            else:
                strTime = f"{hours:02d}:{minutes:02d}:{seconds:02d}"

            
        except Exception as e:
            raise e
        finally:
            return numTime,strTime

    
        


    
"""
测试代码
"""   
# cfg = pd.DBCONFIG()
# cfg.ip = "localhost"
# cfg.port = 3306
# cfg.username = "root"
# cfg.password = "123456"
# cfg.dbname = "spdb"

# ctx  = pd.DBPool_CreateContext(cfg)
# handle = pd.DBPool_GetConnection(ctx)
# if handle is None:
#     print("connect db failed")
# else:
#     print("connect db success")
#     sql = "select * from dev_to_spb"
#     data = pd.DBPool_QuerySingleSQL(handle,sql)
#     pd.DBPool_FreeConnection(handle)

#     print("查询结果:")
#     for row in data:
#         print(row) 

#     obDbinf = pd.DBCONFIG()
#     obDbinf.ip = "192.168.149.129"
#     obDbinf.port = 5236
#     obDbinf.dbname = ""
#     obDbinf.username = "sysdba"
#     obDbinf.password = "Lyz1234!"
#     obDbinf.dbType = pd.DBType.TYPE_DAMENG_DB

#     pd.DbPool_ReConfigConnectionPool(ctx,obDbinf)

#     handle = pd.DBPool_GetConnection(ctx)
#     DLLdata = pd.DBPool_GetTableDDLInf(handle, "", "DMHR", "CITY")

#     print("查询结果:")
#     for row in DLLdata:
#         print(row)

#     pd.DBPool_FreeConnection(handle)


# pd.DBPool_DestroyContext(ctx)



