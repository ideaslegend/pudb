from .db_connection_pool.connect_db import DbConfigInf, ConnectionPool
from .pool_model import PoolModel, PoolManagerModel
import threading
from typing import Dict, Optional, Any
import uuid


class DbManager:
    """
    数据库连接池管理器 - 单例模式
    统一管理项目中的所有数据库连接池
    """
    
    _instance = None
    _lock = threading.Lock()
    
    def __new__(cls):
        """单例模式实现"""
        if cls._instance is None:
            with cls._lock:
                if cls._instance is None:
                    cls._instance = super(DbManager, cls).__new__(cls)
                    cls._instance._initialized = False
        return cls._instance
    
    def __init__(self):
        """初始化管理器"""
        if hasattr(self, '_initialized') and self._initialized:
            return
        
        self._pools: Dict[str, PoolModel] = {}  # 存储连接池信息
        self._lock = threading.Lock()
        self._initialized = True
    
    def create_connection_pool(self, pmm_info: PoolManagerModel) -> str:
        """
        创建数据库连接池
        
        Args:
            pmm_info: 连接池管理器信息
            db_config: 数据库配置信息
            
        Returns:
            str: 连接池ID
            
        Raises:
            Exception: 当连接池名称已存在或创建失败时
        """
        with self._lock:
            if pmm_info.pool_key in self._pools:
                raise Exception(f"连接池名称 '{pmm_info.pool_key}' 已存在") 
            
            try:
                # 创建连接池对象（构造函数中会自动创建context）
                connection_pool = ConnectionPool(pmm_info.db_config)
                
                # 生成唯一的连接池ID
                pool_id = str(uuid.uuid4())
                
                pool_info = PoolModel()
                pool_info['id'] = pool_id
                pool_info['name'] = pmm_info.pool_name
                pool_info['pool'] = connection_pool
                pool_info['config'] = pmm_info.db_config
                pool_info['db_type'] = self._get_db_type_name(pmm_info.db_config.dbType)
                # 存储连接池信息
                self._pools[pmm_info.pool_key] = pool_info
                
                print(f"连接池 '{pmm_info.pool_key}' 创建成功，ID: {pool_id}")
                return pool_id
                
            except Exception as e:
                raise Exception(f"创建连接池失败: {str(e)}")
    
    def get_connection_pool(self, pool_key: str) -> Optional[ConnectionPool]:
        """
        获取指定名称的连接池对象
        
        Args:
            pool_key: 连接池名称
            
        Returns:
            ConnectionPool: 连接池对象，如果不存在返回None
        """
        if pool_key in self._pools:
            return self._pools[pool_key]['pool']
        return None
    
    
    def get_connection(self, pool_key: str):
        """
        从指定连接池获取数据库连接
        
        Args:
            pool_key: 连接池名称
            
        Returns:
            连接句柄
            
        Raises:
            Exception: 当连接池不存在或获取连接失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.GetConnection()
        except Exception as e:
            raise Exception(f"从连接池 '{pool_key}' 获取连接失败: {str(e)}")
    
    def free_connection(self, pool_key: str, handle):
        """
        归还数据库连接到指定连接池
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            
        Raises:
            Exception: 当连接池不存在或归还连接失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            pool.FreeConnection(handle)
        except Exception as e:
            raise Exception(f"归还连接到连接池 '{pool_key}' 失败: {str(e)}")
    
    def execute_sql(self, pool_key: str, handle, sql: str):
        """
        在指定连接池的连接上执行SQL语句
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            sql: SQL语句
            
        Returns:
            执行结果
            
        Raises:
            Exception: 当连接池不存在或执行失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.ExeSQL(handle, sql)
        except Exception as e:
            raise Exception(f"在连接池 '{pool_key}' 执行SQL失败: {str(e)}")
    
    def query_single_sql(self, pool_key: str, handle, sql: str):
        """
        在指定连接池的连接上执行单条查询SQL
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            sql: 查询SQL语句
            
        Returns:
            查询结果列表
            
        Raises:
            Exception: 当连接池不存在或查询失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        print(pool.DB_CONFIG.ip)
        try:
            return pool.QuerySingleSQL(handle, sql)
        except Exception as e:
            raise Exception(f"在连接池 '{pool_key}' 执行查询失败: {str(e)}")
    
    def query_multiple_sql(self, pool_key: str, handle, sql: str):
        """
        在指定连接池的连接上执行多条查询SQL
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            sql: 查询SQL语句
            
        Returns:
            查询结果字典
            
        Raises:
            Exception: 当连接池不存在或查询失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.QueryMultipleSQL(handle, sql)
        except Exception as e:
            raise Exception(f"在连接池 '{pool_key}' 执行多查询失败: {str(e)}")
    
    def get_table_info(self, pool_key: str, handle, table_name: str):
        """
        获取指定表的信息
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            table_name: 表名
            
        Returns:
            表信息列表
            
        Raises:
            Exception: 当连接池不存在或获取失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.GetTableINF(handle, table_name)
        except Exception as e:
            raise Exception(f"在连接池 '{pool_key}' 获取表信息失败: {str(e)}")
    
    def get_table_ddl(self, pool_key: str, handle, db_name: str, schema: str, table: str):
        """
        获取指定表的DDL信息
        
        Args:
            pool_key: 连接池名称
            handle: 连接句柄
            db_name: 数据库名
            schema: 模式名
            table: 表名
            
        Returns:
            DDL信息列表
            
        Raises:
            Exception: 当连接池不存在或获取失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.GetTableDDLInf(handle, db_name, schema, table)
        except Exception as e:
            raise Exception(f"在连接池 '{pool_key}' 获取表DDL失败: {str(e)}")
    
    def check_pool_state(self, pool_key: str) -> bool:
        """
        检查指定连接池的状态
        
        Args:
            pool_key: 连接池名称
            
        Returns:
            bool: True表示连接池可用，False表示不可用
            
        Raises:
            Exception: 当连接池不存在时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.CheckConnectionPoolState()
        except Exception as e:
            raise Exception(f"检查连接池 '{pool_key}' 状态失败: {str(e)}")
    
    def reconfig_pool(self, pool_key: str, new_db_config: DbConfigInf):
        """
        重新配置指定连接池
        
        Args:
            pool_key: 连接池名称
            new_db_config: 新的数据库配置
            
        Raises:
            Exception: 当连接池不存在或重配置失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            pool.ReConfigConnectionPool(new_db_config)
            self._pools[pool_key]['config'] = new_db_config
            self._pools[pool_key]['db_type'] = self._get_db_type_name(new_db_config.dbType)
            print(f"连接池 '{pool_key}' 重配置成功")
        except Exception as e:
            raise Exception(f"重配置连接池 '{pool_key}' 失败: {str(e)}")
    
    def destroy_pool(self, pool_key: str):
        """
        销毁指定连接池
        
        Args:
            pool_key: 连接池名称
            
        Raises:
            Exception: 当连接池不存在或销毁失败时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        try:
            # 删除连接池引用，连接池对象的析构函数会自动清理资源
            del self._pools[pool_key]
            #print(f"连接池 '{pool_key}' 已销毁")
        except Exception as e:
            raise Exception(f"销毁连接池 '{pool_key}' 失败: {str(e)}")
    
    def get_pool_info(self, pool_key: str) -> Optional[Dict[str, Any]]:
        """
        获取指定连接池的信息
        
        Args:
            pool_key: 连接池名称
            
        Returns:
            连接池信息字典，如果不存在返回None
        """
        if pool_key not in self._pools:
            return None
        
        pool_info = self._pools[pool_key].copy()
        pool = pool_info['pool']
        
        # 添加运行时信息
        pool_info.update({
            'start_time': pool.get_start_time(),
            'last_use_time': pool.get_last_use_time(),
            'alive_time': pool.get_alive_time()
        })
        
        # 移除对象引用，只保留基础信息
        del pool_info['pool']
        
        return pool_info
    
    def list_pools(self) -> Dict[str, Dict[str, Any]]:
        """
        列出所有连接池的信息
        
        Returns:
            所有连接池信息的字典
        """
        pools_info = {}
        for pool_key in self._pools.keys():
            pools_info[pool_key] = self.get_pool_info(pool_key)
        return pools_info
    
    def get_pool_alive_time(self, pool_key: str):
        """
        获取连接池的存活时间（通过底层接口）
        
        Args:
            pool_key: 连接池名称
            
        Returns:
            tuple: (毫秒数, 格式化时间字符串)
            
        Raises:
            Exception: 当连接池不存在时
        """
        if pool_key not in self._pools:
            raise Exception(f"连接池 '{pool_key}' 不存在")
        
        pool = self._pools[pool_key]['pool']
        
        try:
            return pool.GetConnectionPoolAlivedTime()
        except Exception as e:
            raise Exception(f"获取连接池 '{pool_key}' 存活时间失败: {str(e)}")
    
    def _get_db_type_name(self, db_type: int) -> str:
        """
        获取数据库类型名称
        
        Args:
            db_type: 数据库类型编号
            
        Returns:
            数据库类型名称
        """
        db_types = {
            0: "MySQL",
            1: "SQLite", 
            2: "KingBase",
            3: "DaMeng",
            4: "Oracle",
            5: "PostgreSQL",
            6: "SQLServer",
            7: "MongoDB",
            8: "HighGo"
        }
        return db_types.get(db_type, f"Unknown({db_type})")
    
    def __del__(self):
        """析构函数 - 清理所有连接池"""
        try:
            for pool_key in list(self._pools.keys()):
                self.destroy_pool(pool_key)
        except:
            pass


# 创建单例实例
db_manager = DbManager()
