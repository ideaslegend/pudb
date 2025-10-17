# 基于上下文的调用pyd的python数据库连接池

## 1、整体架构

底层：基于pybind11技术编译的C++动态链接库pu_db.pyd

连接池：对pu_db.pyd调用封装的python对象->ConnectionPool

连接池管理器：对ConnectionPool的管理类（暂时未实现）

控制层：（暂未实现）

接口层：基于FastAPI可调用的接口（暂未实现）