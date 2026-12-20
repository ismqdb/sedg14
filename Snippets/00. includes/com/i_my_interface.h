/* ******************************************************************************** */

#ifndef I_MY_INTERFACE_H
#define I_MY_INTERFACE_H

/* ******************************************************************************** */

#include "h_result.h"
#include "guid.h"
#include "i_unknown.h"

/* ******************************************************************************** */

typedef struct i_my_interface i_my_interface;

/* ******************************************************************************** */

struct i_my_interface_vtbl {
    h_result    (*query_interface)   (i_my_interface *this, REFIID riid, void **ppv_object);
    u_long32    (*add_ref)           (i_my_interface *this);
    u_long32    (*release)          (i_my_interface *this);

    void        (*say_hello)         (i_my_interface*);
};

/* ******************************************************************************** */

struct i_my_interface {
    struct i_my_interface_vtbl *lpvtbl;
};

/* ******************************************************************************** */

static const GUID iid_i_my_interface = { 
    0x12345678, 
    0x1234, 
    0x1234,
    {
        0x12,0x34,0x12,0x34,0x12,0x34,0x12,0x34
    } 
};

/* ******************************************************************************** */

#endif /* I_MY_INTERFACE_H */

/* ******************************************************************************** */