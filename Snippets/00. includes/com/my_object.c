/* ******************************************************************************** */

#include "my_object.h"

/* ******************************************************************************** */

u_long32 my_add_ref(i_my_interface *this){
    my_object *obj = (my_object*)this;
    return ++obj->ref_count;
}

/* ******************************************************************************** */

u_long32 my_release(i_my_interface *this){
    my_object *obj = (my_object*)this;
    u_long32 count = --obj->ref_count;

    if(count == 0)
        free(obj);

    return count;
}

/* ******************************************************************************** */

h_result my_query_interface(i_my_interface *this, REFIID riid, void **ppv_object){
    if(!ppv_object)
        return E_POINTER;

    if(is_equal_guid(riid, &iid_i_unknown) || is_equal_guid(riid, &iid_i_my_interface)){
        *ppv_object = this;
        my_add_ref(this);
        return S_OK;
    }

    *ppv_object = NULL;
    return E_NOINTERFACE;
}

/* ******************************************************************************** */

void my_say_hello(i_my_interface* this) {
    printf("Hello from pure C COM (with our own i_unknown)!\n");
}

/* ******************************************************************************** */

h_result create_my_object(i_my_interface **pp_obj){
    struct i_my_interface_vtbl *my_vtbl = 
        (struct i_my_interface_vtbl*)malloc(sizeof(struct i_my_interface_vtbl)); 

    my_vtbl->query_interface = my_query_interface;
    my_vtbl->add_ref = my_add_ref;
    my_vtbl->release = my_release;
    my_vtbl->say_hello = my_say_hello;

    if(!pp_obj)
        return E_POINTER;

    my_object *obj = (my_object*)malloc(sizeof(my_object));

    if(!obj){
        return E_OUTOFMEMORY;
    }

    obj->interface.lpvtbl = my_vtbl;
    obj->ref_count = 1;

    *pp_obj = &obj->interface;

    return S_OK;
}

/* ******************************************************************************** */