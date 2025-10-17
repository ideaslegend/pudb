from typing import TypedDict, Optional
from .db_connection_pool.connect_db import DbConfigInf, ConnectionPool

class PoolManagerModel:
    def __init__(self, pool_key: str = "", pool_name: str = "", db_config: Optional[DbConfigInf] = None):
        self.pool_key = pool_key
        self.pool_name = pool_name
        self.db_config = db_config

class PoolModel(TypedDict):
    """连接池信息模型的类型定义"""
    id: str
    name: str
    pool: ConnectionPool
    config: DbConfigInf
    db_type: str