"""
数据库管理模块

提供统一的数据库连接池管理功能，支持多种数据库类型：
- MySQL (0)
- SQLite (1) 
- KingBase (2)
- DaMeng (3)
- Oracle (4)
- PostgreSQL (5)
- SQLServer (6)
- MongoDB (7)
- HighGo (8)

使用方式：
    from db_manager import db_manager, DbConfigInf, PoolManagerModel
    
    # 创建数据库配置
    config = DbConfigInf()
    config.ip = "localhost"
    config.port = 3306
    config.username = "root"
    config.password = "password"
    config.dbname = "test_db"
    config.dbType = 0  # MySQL
    
    # 创建连接池管理器模型
    pmm = PoolManagerModel(
        pool_key="mysql_pool",
        pool_name="MySQL主数据库连接池",
        db_config=config
    )
    
    # 创建连接池
    pool_id = db_manager.create_connection_pool(pmm)
    
    # 获取连接
    handle = db_manager.get_connection("mysql_pool")
    
    # 执行查询
    result = db_manager.query_single_sql("mysql_pool", handle, "SELECT * FROM users")
    
    # 归还连接
    db_manager.free_connection("mysql_pool", handle)
"""

from .db_manager import DbManager, db_manager
from .db_connection_pool.connect_db import DbConfigInf, ConnectionPool
from .pool_model import PoolModel, PoolManagerModel

__all__ = [
    'DbManager',
    'db_manager', 
    'DbConfigInf',
    'ConnectionPool',
    'PoolModel',
    'PoolManagerModel'
]
