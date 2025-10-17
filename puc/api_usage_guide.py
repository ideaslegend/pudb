"""
DbManager API 使用指南

演示新版本 API 的使用方法和最佳实践
"""

from db_manager import db_manager, DbConfigInf, PoolManagerModel


def create_pool_examples():
    """演示不同的连接池创建方式"""
    
    print("=== DbManager API 使用指南 ===\n")
    
    # 示例1：标准的生产环境配置
    print("1. 标准生产环境配置：")
    prod_config = DbConfigInf()
    prod_config.ip = "prod-db.company.com"
    prod_config.port = 3306
    prod_config.username = "app_user"
    prod_config.password = "secure_password"
    prod_config.dbname = "production_db"
    prod_config.dbType = 0  # MySQL
    prod_config.initSize = 10
    prod_config.maxSize = 50
    prod_config.maxIdleTime = 300
    prod_config.connectionTimeout = 30
    
    prod_pmm = PoolManagerModel(
        pool_key="prod_main",  # 简短易记的键名
        pool_name="生产环境主数据库连接池",  # 详细的描述
        db_config=prod_config
    )
    
    print(f"  Pool Key: {prod_pmm.pool_key}")
    print(f"  Pool Name: {prod_pmm.pool_name}")
    print(f"  Database: {prod_pmm.db_config.dbname}@{prod_pmm.db_config.ip}:{prod_pmm.db_config.port}")
    print()
    
    # 示例2：测试环境配置
    print("2. 测试环境配置：")
    test_config = DbConfigInf()
    test_config.ip = "localhost"
    test_config.port = 3306
    test_config.username = "test_user"
    test_config.password = "test123"
    test_config.dbname = "test_db"
    test_config.dbType = 0  # MySQL
    test_config.initSize = 2
    test_config.maxSize = 10
    
    test_pmm = PoolManagerModel(
        pool_key="test_env",
        pool_name="测试环境数据库连接池",
        db_config=test_config
    )
    
    print(f"  Pool Key: {test_pmm.pool_key}")
    print(f"  Pool Name: {test_pmm.pool_name}")
    print(f"  Database: {test_pmm.db_config.dbname}@{test_pmm.db_config.ip}:{test_pmm.db_config.port}")
    print()
    
    # 示例3：多数据库类型配置
    print("3. 多数据库类型示例：")
    
    # DaMeng 数据库
    dm_config = DbConfigInf()
    dm_config.ip = "192.168.1.100"
    dm_config.port = 5236
    dm_config.username = "sysdba"
    dm_config.password = "dameng123"
    dm_config.dbname = ""
    dm_config.dbType = 3  # DaMeng
    dm_config.initSize = 3
    dm_config.maxSize = 15
    
    dm_pmm = PoolManagerModel(
        pool_key="dm_archive",
        pool_name="达梦数据库归档连接池",
        db_config=dm_config
    )
    
    # PostgreSQL 数据库
    pg_config = DbConfigInf()
    pg_config.ip = "pg-server.company.com"
    pg_config.port = 5432
    pg_config.username = "postgres"
    pg_config.password = "pg_password"
    pg_config.dbname = "analytics_db"
    pg_config.dbType = 5  # PostgreSQL
    pg_config.initSize = 5
    pg_config.maxSize = 25
    
    pg_pmm = PoolManagerModel(
        pool_key="pg_analytics",
        pool_name="PostgreSQL分析数据库连接池",
        db_config=pg_config
    )
    
    pools = [dm_pmm, pg_pmm]
    for pmm in pools:
        db_type_names = {0: "MySQL", 1: "SQLite", 2: "KingBase", 3: "DaMeng", 
                        4: "Oracle", 5: "PostgreSQL", 6: "SQLServer", 7: "MongoDB", 8: "HighGo"}
        db_type_name = db_type_names.get(pmm.db_config.dbType, "Unknown")
        print(f"  {db_type_name}: {pmm.pool_key} -> {pmm.pool_name}")
    
    print()


def best_practices():
    """最佳实践建议"""
    
    print("=== 最佳实践建议 ===\n")
    
    practices = [
        {
            "title": "1. Pool Key 命名规范",
            "description": "使用简短、有意义的键名",
            "examples": [
                "prod_main - 生产环境主库",
                "test_user - 测试环境用户库", 
                "cache_redis - Redis缓存连接",
                "log_es - Elasticsearch日志库"
            ]
        },
        {
            "title": "2. Pool Name 描述规范", 
            "description": "使用详细的中文描述，便于运维管理",
            "examples": [
                "生产环境主数据库连接池",
                "用户服务PostgreSQL连接池",
                "订单系统DaMeng数据库连接池",
                "日志分析ElasticSearch连接池"
            ]
        },
        {
            "title": "3. 连接池大小配置",
            "description": "根据业务场景合理配置连接池大小",
            "examples": [
                "高并发场景: initSize=20, maxSize=100",
                "中等负载: initSize=10, maxSize=50", 
                "轻量应用: initSize=5, maxSize=20",
                "测试环境: initSize=2, maxSize=10"
            ]
        },
        {
            "title": "4. 超时配置",
            "description": "根据网络环境和业务需求配置超时时间",
            "examples": [
                "本地网络: connectionTimeout=10s, maxIdleTime=300s",
                "跨机房: connectionTimeout=30s, maxIdleTime=600s",
                "云环境: connectionTimeout=15s, maxIdleTime=450s"
            ]
        }
    ]
    
    for practice in practices:
        print(f"{practice['title']}:")
        print(f"  {practice['description']}")
        for example in practice['examples']:
            print(f"    - {example}")
        print()


def usage_patterns():
    """常见使用模式"""
    
    print("=== 常见使用模式 ===\n")
    
    print("1. 基本使用模式：")
    print("""
    # 1. 创建配置
    config = DbConfigInf()
    config.ip = "localhost"
    config.port = 3306
    # ... 其他配置
    
    # 2. 创建管理器模型
    pmm = PoolManagerModel(
        pool_key="my_pool",
        pool_name="我的数据库连接池", 
        db_config=config
    )
    
    # 3. 创建连接池
    pool_id = db_manager.create_connection_pool(pmm)
    
    # 4. 使用连接池
    handle = db_manager.get_connection("my_pool")
    result = db_manager.query_single_sql("my_pool", handle, "SELECT 1")
    db_manager.free_connection("my_pool", handle)
    """)
    
    print("2. 批量创建连接池：")
    print("""
    # 配置多个数据库连接
    db_configs = [
        {"key": "user_db", "name": "用户数据库", "host": "user-db.com"},
        {"key": "order_db", "name": "订单数据库", "host": "order-db.com"},
        {"key": "log_db", "name": "日志数据库", "host": "log-db.com"}
    ]
    
    for cfg in db_configs:
        db_config = DbConfigInf()
        db_config.ip = cfg["host"]
        # ... 设置其他参数
        
        pmm = PoolManagerModel(
            pool_key=cfg["key"],
            pool_name=cfg["name"],
            db_config=db_config
        )
        
        try:
            db_manager.create_connection_pool(pmm)
            print(f"✓ {cfg['name']} 创建成功")
        except Exception as e:
            print(f"✗ {cfg['name']} 创建失败: {e}")
    """)
    
    print("3. 连接池监控：")
    print("""
    # 获取所有连接池状态
    pools = db_manager.list_pools()
    for pool_key, info in pools.items():
        print(f"Pool: {pool_key}")
        print(f"  Name: {info['name']}")
        print(f"  Type: {info['db_type']}")
        print(f"  Alive: {info['alive_time']}")
        print(f"  Last Used: {info['last_use_time']}")
    """)


if __name__ == "__main__":
    create_pool_examples()
    best_practices()
    usage_patterns()
