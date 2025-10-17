from sqlalchemy import create_mock_engine, Column, Integer, String, CHAR, Date, DECIMAL, select, func, Float
from sqlalchemy.orm import declarative_base

# 步骤1：根据<table_data>定义表结构信息
Base = declarative_base()

class Order(Base):
    __tablename__ = 'orders'
    order_id = Column("order_id", Integer, primary_key=True, key="order_id")
    user_id = Column("user_id",Integer,key="user_id")
    total_amount = Column("total_amount",Float,key="total_amount")
    create_time = Column("create_time",Date,key="create_time")

class User(Base):
    __tablename__ = 'users'
    user_id = Column("user_id",Integer,primary_key=True, key="user_id")
    user_name = Column("user_name",String,key="user_name")
    city = Column("city",String,key="city")

# 步骤2：编写查询规则并设置中文别名
order_table = Order.__table__.alias('o')
user_table = User.__table__.alias('u')

join_query = select(
    order_table.c.order_id.label('订单ID'),
    user_table.c.user_name.label('用户名'),
    func.sum(order_table.c.total_amount).label('总消费金额')
).join(user_table, order_table.c.user_id == user_table.c.user_id)

filtered_query = join_query.where(
    (order_table.c.create_time >= '2024-01-01'),
    (user_table.c.city == 'Beijing')
)

final_query = filtered_query.group_by(
    user_table.c.city
).having(
    func.sum(order_table.c.total_amount) > 10000
)

# 步骤3：创建模拟数据库引擎并打印SQL
engine = create_mock_engine("dm+dmPython://", lambda *args, **kwargs: None)
sql_str = str(final_query.compile(engine, compile_kwargs={"literal_binds": True}))
sql_str = ' '.join(sql_str.split())
print(sql_str)