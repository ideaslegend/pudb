"""
DbManager 使用示例

演示如何使用单例模式的数据库连接池管理器

更新说明：
- ConnectionPool 现在具有更高的内聚性
- context 已集成到 ConnectionPool 对象内部
- 用户无需关心 context 的管理，所有操作通过 DbManager 统一处理
- API 更新：create_connection_pool 现在接受 PoolManagerModel 参数
- 连接池使用 pool_key 作为唯一标识符，支持更灵活的命名
"""

from data_source.db_manager import db_manager, DbConfigInf, PoolManagerModel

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
                
def example_usage():
    """演示 DbManager 的基本使用方法"""
    
    # 示例1：创建 MySQL 连接池
    print("=== 创建 MySQL 连接池 ===")
    mysql_config = DbConfigInf()
    mysql_config.ip = "localhost"
    mysql_config.port = 3306
    mysql_config.username = "root"
    mysql_config.password = "123456"
    mysql_config.dbname = "spdb"
    mysql_config.dbType = 0  # MySQL
    mysql_config.initSize = 5
    mysql_config.maxSize = 20
    
    # 创建连接池管理器模型
    mysql_pmm = PoolManagerModel(
        pool_key="mysql_pool",
        pool_name="MySQL主数据库连接池",
        db_config=mysql_config
    )
    
    try:
        mysql_pool_id = db_manager.create_connection_pool(mysql_pmm)
        print(f"MySQL 连接池创建成功，ID: {mysql_pool_id}")
    except Exception as e:
        print(f"创建 MySQL 连接池失败: {e}")
        return
    
    # 示例2：创建 DaMeng 连接池
    print("\n=== 创建 DaMeng 连接池 ===")
    dameng_config = DbConfigInf()
    dameng_config.ip = "192.168.149.129"
    dameng_config.port = 5236
    dameng_config.username = "sysdba"
    dameng_config.password = "Lyz1234!"
    dameng_config.dbname = ""
    dameng_config.dbType = 3  # DaMeng
    dameng_config.initSize = 3
    dameng_config.maxSize = 10
    
    # 创建连接池管理器模型
    dameng_pmm = PoolManagerModel(
        pool_key="dameng_pool",
        pool_name="DaMeng数据库连接池",
        db_config=dameng_config
    )
    
    try:
        dameng_pool_id = db_manager.create_connection_pool(dameng_pmm)
        print(f"DaMeng 连接池创建成功，ID: {dameng_pool_id}")
    except Exception as e:
        print(f"创建 DaMeng 连接池失败: {e}")
    
    # 示例3：列出所有连接池
    print("\n=== 当前所有连接池信息 ===")
    pools_info = db_manager.list_pools()
    for pool_key, info in pools_info.items():
        print(f"连接池键: {pool_key}")
        print(f"  - ID: {info['id']}")
        print(f"  - 连接池名称: {info['name']}")
        print(f"  - 数据库类型: {info['db_type']}")
        print(f"  - 创建时间: {info['start_time']}")
        print(f"  - 最后使用时间: {info['last_use_time']}")
        print(f"  - 存活时间: {info['alive_time']}")
        print()
    
    # 示例4：检查连接池状态
    print("=== 检查连接池状态 ===")
    try:
        mysql_state = db_manager.check_pool_state("mysql_pool")
        print(f"Mysql 连接池状态: {'可用' if mysql_state else '不可用'}")

        dameng_state = db_manager.check_pool_state("dameng_pool")
        print(f"Dameng 连接池状态: {'可用' if dameng_state else '不可用'}")
    except Exception as e:
        print(f"检查 Dameng 连接池状态失败: {e}")
    
    # 示例5：使用连接池执行操作
    print("\n=== 使用连接池执行mysql数据库操作 ===")
    try:
        # 获取连接
        handle = db_manager.get_connection("mysql_pool")
        print("获取 MySQL 连接成功")
        
        # 执行查询（这里只是示例，实际SQL根据数据库内容调整）
        try:
            sql = get_sql_from_file("./sq_mysql.sql")
            result = db_manager.query_single_sql("mysql_pool", handle, sql)
            
            for row in result:
              print(row) 
        except Exception as e:
            print(f"执行查询失败: {e}")
        
        # 归还连接
        db_manager.free_connection("mysql_pool", handle)
        print("连接已归还")
        
    except Exception as e:
        print(f"连接操作失败: {e}")

    print("\n=== 使用连接池执行Dameng数据库操作 ===")
    try:
        # 获取连接
        handle = db_manager.get_connection("dameng_pool")
        if handle is not None:
            print("获取 Dameng 连接成功")
        
        # 执行查询（这里只是示例，实际SQL根据数据库内容调整）
        try:
            
            sql = get_sql_from_file("./sq_dameng.sql")
            print(f"执行SQL: {sql}")
            result = db_manager.query_single_sql("dameng_pool", handle, "select * from DMHR.CITY")
            #print(f"查询结果: {result}")
            for row in result:
              print(row) 
        except Exception as e:
            print(f"执行查询失败: {e}")
        
        # 归还连接
        db_manager.free_connection("mysql_pool", handle)
        print("连接已归还")
        
    except Exception as e:
        print(f"连接操作失败: {e}")
    
    # 示例6：获取连接池详细信息
    print("\n=== 获取连接池详细信息 ===")
    mysql_info = db_manager.get_pool_info("mysql_pool")
    if mysql_info:
        print(f"MySQL 连接池详细信息:")
        for key, value in mysql_info.items():
            if key != 'config':  # 配置信息包含敏感数据，不显示
                print(f"  {key}: {value}")
    
    # # 示例6.1：演示 PoolManagerModel 的灵活性
    # print("\n=== 演示不同的连接池配置方式 ===")
    
    # # 方式1：完整配置
    # oracle_config = DbConfigInf()
    # oracle_config.ip = "192.168.1.200"
    # oracle_config.port = 1521
    # oracle_config.username = "system"
    # oracle_config.password = "oracle123"
    # oracle_config.dbname = "ORCL"
    # oracle_config.dbType = 4  # Oracle
    # oracle_config.initSize = 2
    # oracle_config.maxSize = 15
    
    # oracle_pmm = PoolManagerModel(
    #     pool_key="oracle_prod",  # 简洁的键名
    #     pool_name="Oracle生产环境数据库连接池",  # 详细的描述性名称
    #     db_config=oracle_config
    # )
    
    # try:
    #     oracle_pool_id = db_manager.create_connection_pool(oracle_pmm)
    #     print(f"Oracle 连接池创建成功，键: oracle_prod, ID: {oracle_pool_id}")
        
    #     # 立即销毁用于演示
    #     db_manager.destroy_pool("oracle_prod")
    #     print("Oracle 连接池已销毁（演示用）")
    # except Exception as e:
    #     print(f"Oracle 连接池操作失败: {e}")
    
    # 示例7：重新配置连接池
    # print("\n=== 重新配置连接池 ===")
    # try:
    #     new_config = DbConfigInf()
    #     new_config.ip = "localhost"
    #     new_config.port = 3306
    #     new_config.username = "root"
    #     new_config.password = "new_password"
    #     new_config.dbname = "new_test_db"
    #     new_config.dbType = 0  # MySQL
    #     new_config.initSize = 8
    #     new_config.maxSize = 30
        
    #     db_manager.reconfig_pool("mysql_pool", new_config)
    #     print("MySQL 连接池重配置成功")
    # except Exception as e:
    #     print(f"重配置连接池失败: {e}")
    
    # # 示例8：销毁连接池
    # print("\n=== 销毁连接池 ===")
    # try:
    #     db_manager.destroy_pool("mysql_pool")
    #     print("MySQL 连接池已销毁")
    # except Exception as e:
    #     print(f"销毁连接池失败: {e}")
    
    # try:
    #     db_manager.destroy_pool("dameng_pool")
    #     print("DaMeng 连接池已销毁")
    # except Exception as e:
    #     print(f"销毁 DaMeng 连接池失败: {e}")
    
    # print("\n=== 演示完成 ===")


def demonstrate_singleton():
    """演示单例模式特性"""
    print("=== 验证单例模式 ===")
    
    # 导入管理器
    from data_source.db_manager import db_manager as manager1
    from data_source.db_manager import DbManager
    
    # 创建新实例
    manager2 = DbManager()
    
    # 验证是否为同一个实例
    print(f"manager1 对象ID: {id(manager1)}")
    print(f"manager2 对象ID: {id(manager2)}")
    print(f"是否为同一个实例: {manager1 is manager2}")
    
    # 在一个管理器中创建连接池，在另一个中应该能看到
    test_config = DbConfigInf()
    test_config.ip = "localhost"
    test_config.port = 3306
    test_config.username = "root"
    test_config.password = "123456"
    test_config.dbname = "spdb"
    test_config.dbType = 0
    
    # 创建测试用的连接池管理器模型
    test_pmm = PoolManagerModel(
        pool_key="mysql_pool",
        pool_name="单例测试连接池",
        db_config=test_config
    )
    
    try:
        pool_id = manager1.create_connection_pool(test_pmm)
        print(f"manager1 创建连接池，ID: {pool_id}")
        
        # 通过 manager2 查看连接池
        pools = manager2.list_pools()
        if "mysql_pool" in pools:
            print("manager2 能看到 manager1 创建的连接池 - 单例模式验证成功！")
        else:
            print("manager2 看不到 manager1 创建的连接池 - 单例模式验证失败！")
        
        # 清理
        manager2.destroy_pool("mysql_pool")
        print("测试连接池已清理")
        
    except Exception as e:
        print(f"单例测试失败: {e}")


if __name__ == "__main__":
    # 注意：这个示例需要实际的数据库环境才能完全运行
    # 在没有数据库的情况下，可以注释掉相关部分
    
    print("DbManager 使用示例")
    print("注意：此示例需要实际的数据库环境才能完全运行")
    print()

    
    
    # 演示单例模式（这部分不需要数据库）
    demonstrate_singleton()
    
    print("\n" + "="*50)
    
    # 演示基本功能（需要数据库环境）
    print("基本功能演示（需要数据库环境）:")
    try:
        example_usage()
    except Exception as e:
        print(f"示例运行失败（可能是因为没有数据库环境）: {e}")
