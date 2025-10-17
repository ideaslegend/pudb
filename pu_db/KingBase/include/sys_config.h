#define ACCEPT_TYPE_ARG1 unsigned int

#define ACCEPT_TYPE_ARG2 struct sockaddr *

#define ACCEPT_TYPE_ARG3 int

#define ACCEPT_TYPE_RETURN unsigned int PASCAL

#define ALIGNOF_DOUBLE 8

#define ALIGNOF_INT 4

#define ALIGNOF_LONG 4

#define ALIGNOF_LONG_LONG_INT 8

#undef ALIGNOF_PG_INT128_TYPE

#define ALIGNOF_SHORT 2

#define DEF_PGPORT 54321

#define DEF_PGPORT_STR "54321"

#define FLEXIBLE_ARRAY_MEMBER

#define ENABLE_THREAD_SAFETY 1

#ifdef GETTIMEOFDAY_1ARG
# define gettimeofday(a,b) gettimeofday(a)
#endif

#define HAVE_DECL_FDATASYNC 0

#define HAVE_DECL_F_FULLFSYNC 0

#undef HAVE_DECL_LLVMCREATEGDBREGISTRATIONLISTENER

#undef HAVE_DECL_LLVMCREATEPERFJITEVENTLISTENER

#define HAVE_DECL_LLVMGETHOSTCPUNAME 0

#define HAVE_DECL_LLVMGETHOSTCPUFEATURES 0

#define HAVE_DECL_LLVMORCGETSYMBOLADDRESSIN 0

#define HAVE_DECL_RTLD_GLOBAL 0

#define HAVE_DECL_RTLD_NOW 0

#define HAVE_DECL_STRNLEN 1

#define HAVE_STRTOF 1

#define HAVE_DECL_STRTOLL 1

#define HAVE_DECL_STRTOULL 1

#define HAVE_FCVT 1

#define HAVE_FINITE 1

#define HAVE_FSEEKO 1

#define HAVE_FUNCNAME__FUNCTION 1

#define HAVE_INT_TIMEZONE 1

#define HAVE_IPV6 1

#define HAVE_ISINF 1

#define HAVE_LOCALE_T 1

#if (_MSC_VER > 1200)
#define HAVE_LONG_LONG_INT 1
#endif

#if (_MSC_VER > 1200)
#define HAVE_LONG_LONG_INT_64 1
#endif

#define HAVE_MBSTOWCS_L 1

#define HAVE_MEMMOVE 1

#define HAVE_MEMORY_H 1

#define HAVE_MINIDUMP_TYPE 1

#define HAVE_STRNLEN 1

#if (_MSC_VER >= 1800)
#define HAVE_RINT 1
#endif

#define HAVE_SPINLOCKS 1

#define HAVE_ATOMICS 1

#define HAVE_SSL_CLEAR_OPTIONS 1

#define HAVE_SSL_GET_CURRENT_COMPRESSION 1

#if (_MSC_VER >= 1800)
#define HAVE_STDBOOL_H 1
#endif

#define HAVE_STDLIB_H 1

#define HAVE_STRING_H 1

#ifdef HAVE_LONG_LONG_INT_64
#define HAVE_STRTOLL 1

#if (_MSC_VER < 1800)
#define strtoll _strtoi64
#endif
#endif

#ifdef HAVE_LONG_LONG_INT_64
#define HAVE_STRTOULL 1

#if (_MSC_VER < 1800)
#define strtoull _strtoui64
#endif
#endif

#if (_MSC_VER > 1200)
#define HAVE_STRUCT_ADDRINFO 1
#endif

#if (_MSC_VER > 1200)
#define HAVE_STRUCT_SOCKADDR_STORAGE 1
#endif

#if (_MSC_VER > 1200)
#define HAVE_STRUCT_SOCKADDR_STORAGE_SS_FAMILY 1
#endif

#define HAVE_SYMLINK 1

#define HAVE_SYS_STAT_H 1

#define HAVE_SYS_TYPES_H 1

#define HAVE_UNISTD_H 1

#define HAVE_UTIME 1

#define HAVE_UTIME_H 1

#define HAVE_WCHAR_H 1

#define HAVE_WCSTOMBS_L 1

#define HAVE_WCTYPE_H 1

#define HAVE_X509_GET_SIGNATURE_NID 1

#define HAVE__CONFIGTHREADLOCALE 1

#define HAVE__CPUID 1

#undef HAVE__GET_CPUID

#define INT64_MODIFIER "ll"

#define MAXIMUM_ALIGNOF 8

#define MEMSET_LOOP_LIMIT 1024

#define PACKAGE_BUGREPORT "kingbase-bugs@lists.kingbase.com.cn"

#define PACKAGE_NAME "KingbaseES"

#define PACKAGE_STRING "KingbaseES 8.6"

#define PACKAGE_VERSION "8.6"

#undef PG_INT128_TYPE

#define KB_INT64_TYPE long long int

#define PG_VERSION "12.1"

#define KB_VERSION_NUM 120001

#define PACKAGE_TARNAME "kingbaseql"

#define PG_KRB_SRVNAM "kingbase"

#define KB_VERSION_STR "Kingbase 12.1, compiled by Visual C++ build " CppAsString2(_MSC_VER) ", 64-bit"

#define SIZEOF_BOOL 1

#define SIZEOF_LONG 4

#ifndef _WIN64
#define SIZEOF_SIZE_T 4
#else
#define SIZEOF_SIZE_T 8
#endif

#ifndef _WIN64
#define SIZEOF_VOID_P 4
#else
#define SIZEOF_VOID_P 8
#endif

#define STDC_HEADERS 1

#if (_MSC_VER < 1500)
#define USE_SLICING_BY_8_CRC32C 1
#endif
#if (_MSC_VER >= 1500)
#define USE_SSE42_CRC32C_WITH_RUNTIME_CHECK
#endif

#define USE_SYSV_SHARED_MEMORY 1

#define USE_WIN32_RANDOM 1

#define USE_WIN32_SEMAPHORES 1

#ifndef __cplusplus
#define inline __inline
#endif

#if (_MSC_VER >= 1500)
#define pg_restrict __restrict
#else
#define pg_restrict
#endif

#ifdef KingbaseES

#define KINGBASE_VERSION "V008R006"

#define KINGBASE_VERSION_STR "KingbaseES " ## KINGBASE_VERSION ## " on x64, compiled by Visual C++ build " CppAsString2(_MSC_VER) ", 64-bit"

#define COMMERCIAL_VERSION "V8.0"

#define KINGBASE_COMMERCIAL_VERSION COMMERCIAL_VERSION

#define KINGBASE_COMMERCIAL_VERSION_STR "KingbaseES " ## COMMERCIAL_VERSION ## " on x64, compiled by Visual C++ build " CppAsString2(_MSC_VER) ", 64-bit"

#define BUILD_VERSION "0b267ca"
#define BUILD_BRANCH "* Main_Dev_V9R1C1B2"
#define BUILD_TIME "2023/04/24 11:42:53.02 "

#endif
#define PG_MAJORVERSION "12"
#define LOCALEDIR "/share/locale"
/* defines added by config steps */
#ifndef IGNORE_CONFIGURED_SETTINGS
#define USE_LDAP 1
#define HAVE_LIBZ 1
#define ENABLE_NLS 1
#if  defined(WIN32) || defined(__CYGWIN__)
extern __declspec (dllimport) int block_size;
#else
extern int block_size;
#endif							/* __CYGWIN__ */
#define BLCKSZ block_size
#define BLCKSZ_DEFAULT 8192
#if  defined(WIN32) || defined(__CYGWIN__)
extern __declspec (dllimport) int segment_size;
#else
extern int segment_size;
#endif							/* __CYGWIN__ */
#define RELSEG_SIZE segment_size
#define RELSEG_SIZE_DEFAULT 131072
#define XLOG_BLCKSZ 8192
#define PRODUCT_NAME "TEST"
#define USE_FLOAT4_BYVAL 1
#define FLOAT4PASSBYVAL true
#define USE_FLOAT8_BYVAL 1
#define FLOAT8PASSBYVAL true
#define HAVE_UUID_OSSP
#define HAVE_UUID_H
#define HAVE_LIBXML2
#define USE_LIBXML
#define HAVE_LIBXSLT
#define USE_LIBXSLT
#define USE_OPENSSL 1
#define USE_ICU 1
#define VAL_CONFIGURE "--enable-thread-safety --enable-nls --with-ldap --with-openssl --with-ossp-uuid --with-libxml --with-libxslt --with-icu --with-tcl --with-perl --with-python --with-license-name"
#endif /* IGNORE_CONFIGURED_SETTINGS */
