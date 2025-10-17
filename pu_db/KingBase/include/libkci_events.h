/******************************************************************************
* 版权信息：北京人大金仓信息技术股份有限公司

* 作者：KingbaseES

* 文件名：libkci_events.h

* 功能描述：这个文件包含调用libkci“事件”API的应用程序的定义

* 其它说明：

* 函数列表：
* 1. KCIfireResultCreateEvts
* 2. KCIinstanceData
* 3. KCIregisterEvtProc
* 4. KCIresultInstanceData
* 5. KCIresultSetInstanceData
* 6. KCIsetInstanceData

* 修改记录：
  1.修改时间：

  2.修改人：

  3.修改内容：

******************************************************************************/
#include "libkci_fe.h"      //kci前端接口


#ifndef LIBKCI_EVENTS_H         //如果没有定义宏LIBKCI_EVENTS_H
#define LIBKCI_EVENTS_H     //则定义宏LIBKCI_EVENTS_H

#ifdef __cplusplus //如果定义了宏__cplusplus
extern "C"
{
#endif

typedef struct
{
    KCIConnection      *conn;
} KBEventRegister;

typedef struct
{
    KCIConnection      *conn;
} KBEventConnDestroy;

typedef struct
{
    KCIConnection      *conn;
} KBEventConnReset;

/* 回调事件id */
typedef enum
{
    KBEVT_REGISTER,
    KBEVT_CONNRESET,
    KBEVT_CONNDESTROY,
    KBEVT_RESULTCREATE,
    KBEVT_RESULTCOPY,
    KBEVT_RESULTDESTROY
} KBEventId;

typedef int (*KBEventProc) (KBEventId evtId, void *evtInfo, void *passThrough);



typedef struct
{
    const KCIResult *src;
    KCIResult   *dest;
} KBEventResultCopy;

typedef struct
{
    KCIResult   *result;
} KBEventResultDestroy;

typedef struct
{
    KCIConnection      *conn;
    KCIResult   *result;
} KBEventResultCreate;


/* 获取所提供进程的KCIConnection实例数据。 */
extern void *
KCIinstanceData(const KCIConnection *conn,
               KBEventProc proc);

/* 获取所提供进程的KCIResult实例数据。 */
extern void *
KCIresultInstanceData(const KCIResult *result,
                     KBEventProc proc);

/* 为应用程序创建的KCIResult触发RESULTCREATE事件。 */
extern int
KCIfireResultCreateEvts(KCIConnection *conn,
                        KCIResult *res);

/* 将提供的进程的KCIConnection实例数据设置为data。 */
extern int
KCIsetInstanceData(KCIConnection *conn,
                  KBEventProc proc,
                  void *data);

/* 用给定的KCIConnection注册一个事件进程。 */
extern int
KCIregisterEvtProc(KCIConnection *conn,
                    KBEventProc proc,
                    const char *name,
                    void *passThrough);

/* 将提供的进程的KCIResult实例数据设置为data。 */
extern int
KCIresultSetInstanceData(KCIResult *result,
                        KBEventProc proc,
                        void *data);


#ifdef __cplusplus
}
#endif      //宏__cplusplus结束

#endif      //宏LIBKCI_EVENTS_H结束
