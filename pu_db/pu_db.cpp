#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "PudbFunc.h"
namespace py = pybind11;
using namespace std;


int add(int i, int j) {
    return i + j;
}



class Pet {
public:
    Pet(const std::string& name) : name(name) {}

    void setName(const std::string& name_) { name = name_; }
    const std::string& getName() const { return name; }

private:
    std::string name;
};


PYBIND11_MODULE(pu_db, m) {
    m.doc() = "Multi threaded and multi type database connection pool";

    /**********************数据库接口---BEGIN---*****************************/
    py::enum_<DB_TYPE>(m, "DBType", "Database type enumeration")
        .value("TYPE_MYSQL_DB", DB_TYPE::TYPE_MYSQL_DB, "MySQL database")
        .value("TYPE_SQLITE_DB", DB_TYPE::TYPE_SQLITE_DB, "SQLite database")
        .value("TYPE_KING_BASE_DB", DB_TYPE::TYPE_KING_BASE_DB, "KingBase database")
        .value("TYPE_DAMENG_DB", DB_TYPE::TYPE_DAMENG_DB, "DaMeng database")
        .value("TYPE_ORACLE_DB", DB_TYPE::TYPE_ORACLE_DB, "Oracle database")
        .value("TYPE_POSTGRESQL_DB", DB_TYPE::TYPE_POSTGRESQL_DB, "PostgreSQL database")
        .value("TYPE_SQLSERVER_DB", DB_TYPE::TYPE_SQLSERVER_DB, "SQL Server database")
        .value("TYPE_MONGODB_DB", DB_TYPE::TYPE_MONGODB_DB, "MongoDB database")
        .value("TYPE_HIGHGODB_DB", DB_TYPE::TYPE_HIGHGODB_DB, "HighgoDB database")
        .export_values();

    py::class_<DBCONFIG>(m, "DBCONFIG")
        .def(py::init())
        .def_readwrite("ip", &DBCONFIG::ip)
        .def_readwrite("username", &DBCONFIG::username)
        .def_readwrite("password", &DBCONFIG::password)
        .def_readwrite("dbname", &DBCONFIG::dbname)
        .def_readwrite("port", &DBCONFIG::port)
        .def_readwrite("dbType", &DBCONFIG::dbType)
        .def_readwrite("initSize", &DBCONFIG::initSize)
        .def_readwrite("maxSize", &DBCONFIG::maxSize)
        .def_readwrite("maxIdleTime", &DBCONFIG::maxIdleTime)
        .def_readwrite("connectionTimeout", &DBCONFIG::connectionTimeout)
        .def("DB_TypeToInteger", &DBCONFIG::DB_TypeToInteger)
        .def("IntegerToDB_Type", &DBCONFIG::IntegerToDB_Type);

    m.def("DBPool_TestConnection", &DBPool_TestConnection, "Test connection");

    m.def("DBPool_CreateContext",&DBPool_CreateContext, "Create context");
    m.def("DBPool_DestroyContext", &DBPool_DestroyContext, "Destroy context");
    m.def("DbPool_ReConfigConnectionPool", &DbPool_ReConfigConnectionPool, "Update connection pool");

    m.def("DPPool_GetConnectionPoolAlivedTime", &DPPool_GetConnectionPoolAlivedTime, "Get Connection pool alived time:ms");


    m.def("DBPool_GetConnection", &DBPool_GetConnection, "Create connection by context");
    m.def("DBPool_FreeConnection", &DBPool_FreeConnection, "Free connection by context");

    m.def("DBPool_ExeSQL", &DBPool_ExeSQL, "Execute SQL");

    m.def("DBPool_QueryMultipleSQL", &DBPool_QueryMultipleSQL, "Execute and query Multiple SQLs");
    m.def("DBPool_QuerySingleSQL", &DBPool_QuerySingleSQL, "Execute and query single SQL");

    m.def("DBPool_GetTableINF", &DBPool_GetTableINF, "Get Table Strauct Information");
    m.def("DBPool_GetTableDDLInf", &DBPool_GetTableDDLInf, "Get Table Dll Information");

     /*********************数据库接口---END---******************************/


    ///以下为测试接口

    m.def("add", &add, "A function which adds two numbers");
    py::class_<Pet>(m, "Pet")
        .def(py::init<const std::string&>())
        .def("setName", &Pet::setName)
        .def("getName", &Pet::getName);
        
}