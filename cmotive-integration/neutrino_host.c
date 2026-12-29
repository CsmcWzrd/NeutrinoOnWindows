/* Neutrino GUI extension for the private CMotive runtime. */
#include "host_extensions.h"
#include "neutrino_c.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static const char tag[]="Neutrino.UI.v1";
static void release_ui(void *value) {
    int64_t *session=(int64_t*)value;
    if(session) { neutrino_close(*session); free(session); }
}
int cm_neutrino_call(cm_host_context *ctx,const char *op,cm_host_value *a,
                     cm_host_value *r,char *error,size_t cap) {
    int64_t *session;int64_t result;
    if(!strcmp(op,"open")) {
        session=(int64_t*)malloc(sizeof(*session));
        if(!session)return cm_host_fail(error,cap,"Neutrino: out of memory");
        *session=neutrino_open();
        if(*session<=0) {free(session);return cm_host_fail(error,cap,"%s",neutrino_last_error());}
        r->integer=cm_host_resource_add(ctx,tag,session,release_ui,error,cap);
        if(!r->integer) {release_ui(session);return 0;} return 1;
    }
    if(!strcmp(op,"close")) {
        return cm_host_resource_close(ctx,a[0].integer,tag,error,cap);
    }
    session=(int64_t*)cm_host_resource_get(ctx,a[0].integer,tag,error,cap);
    if(!session)return 0;
    if(!strcmp(op,"window")) {
        if(a[1].integer<1||a[1].integer>16384||a[2].integer<1||a[2].integer>16384)
            return cm_host_fail(error,cap,"Neutrino dimensions outside bounds");
        result=neutrino_window(*session,(int)a[1].integer,(int)a[2].integer,(char*)a[3].data);
    } else if(!strcmp(op,"control")) {
        for(size_t i=2;i<=6;++i) if(a[i].integer<INT_MIN||a[i].integer>INT_MAX)
            return cm_host_fail(error,cap,"Neutrino layout outside native integer bounds");
        result=neutrino_control(*session,a[1].integer,(int)a[2].integer,(int)a[3].integer,
            (int)a[4].integer,(int)a[5].integer,(int)a[6].integer,(char*)a[7].data);
    } else if(!strcmp(op,"show")) result=neutrino_show(*session,a[1].integer);
    else if(!strcmp(op,"run")) result=neutrino_run(*session);
    else if(!strcmp(op,"set_text")) result=neutrino_set_text(*session,a[1].integer,(char*)a[2].data);
    else if(!strcmp(op,"set_visible") || !strcmp(op,"set_enabled") ||
            !strcmp(op,"set_checked") || !strcmp(op,"set_value")) {
        if(a[2].integer<INT_MIN || a[2].integer>INT_MAX)
            return cm_host_fail(error,cap,"Neutrino value outside native integer bounds");
        if(!strcmp(op,"set_visible"))result=neutrino_set_visible(*session,a[1].integer,(int)a[2].integer);
        else if(!strcmp(op,"set_enabled"))result=neutrino_set_enabled(*session,a[1].integer,(int)a[2].integer);
        else if(!strcmp(op,"set_checked"))result=neutrino_set_checked(*session,a[1].integer,(int)a[2].integer);
        else result=neutrino_set_value(*session,a[1].integer,(int)a[2].integer);
    } else if(!strcmp(op,"set_layout")) {
        for(size_t i=2;i<=5;++i)if(a[i].integer<INT_MIN||a[i].integer>INT_MAX)
            return cm_host_fail(error,cap,"Neutrino layout outside native integer bounds");
        result=neutrino_set_layout(*session,a[1].integer,(int)a[2].integer,(int)a[3].integer,(int)a[4].integer,(int)a[5].integer);
    } else if(!strcmp(op,"get_text")) {
        const char* value=neutrino_get_text(*session,a[1].integer);
        if(!value)return cm_host_fail(error,cap,"Neutrino: %s",neutrino_last_error());
        return cm_host_return_string(r,value,strlen(value),error,cap);
    } else if(!strcmp(op,"pump"))result=neutrino_pump(*session);
    else if(!strcmp(op,"poll_event"))result=neutrino_poll_event(*session);
    else if(!strcmp(op,"event_control"))result=neutrino_event_control(*session);
    else if(!strcmp(op,"event_arg1"))result=neutrino_event_arg1(*session);
    else if(!strcmp(op,"event_arg2"))result=neutrino_event_arg2(*session);
    else if(!strcmp(op,"event_dropped"))result=neutrino_event_dropped(*session);
    else if(!strcmp(op,"append_item"))result=neutrino_append_item(*session,a[1].integer,(char*)a[2].data);
    else if(!strcmp(op,"get_item")) {
        if(a[2].integer<INT_MIN||a[2].integer>INT_MAX)
            return cm_host_fail(error,cap,"Neutrino index outside native integer bounds");
        const char* value=neutrino_get_item(*session,a[1].integer,(int)a[2].integer);
        if(!value)return cm_host_fail(error,cap,"Neutrino: %s",neutrino_last_error());
        return cm_host_return_string(r,value,strlen(value),error,cap);
    } else if(!strcmp(op,"selected_index"))result=neutrino_selected_index(*session,a[1].integer);
    else if(!strcmp(op,"set_content_size")||!strcmp(op,"set_scroll")) {
        for(size_t i=2;i<=3;++i)if(a[i].integer<INT_MIN||a[i].integer>INT_MAX)
            return cm_host_fail(error,cap,"Neutrino content/scroll outside native integer bounds");
        if(!strcmp(op,"set_content_size"))result=neutrino_set_content_size(*session,a[1].integer,(int)a[2].integer,(int)a[3].integer);
        else result=neutrino_set_scroll(*session,a[1].integer,(int)a[2].integer,(int)a[3].integer);
    }
    else if(!strcmp(op,"get_value"))result=neutrino_get_value(*session,a[1].integer);
    else if(!strcmp(op,"get_checked"))result=neutrino_get_checked(*session,a[1].integer);
    else if(!strcmp(op,"is_visible"))result=neutrino_is_visible(*session,a[1].integer);
    else if(!strcmp(op,"is_enabled"))result=neutrino_is_enabled(*session,a[1].integer);
    else if(!strcmp(op,"item_count"))result=neutrino_item_count(*session,a[1].integer);
    else if(!strcmp(op,"scroll_x"))result=neutrino_scroll_x(*session,a[1].integer);
    else if(!strcmp(op,"scroll_y"))result=neutrino_scroll_y(*session,a[1].integer);
    else if(!strcmp(op,"set_range")) {
        if(a[2].integer<INT_MIN||a[2].integer>INT_MAX)return cm_host_fail(error,cap,"Neutrino native integer bounds");
        if(a[3].integer<INT_MIN||a[3].integer>INT_MAX)return cm_host_fail(error,cap,"Neutrino native integer bounds");
        result=neutrino_set_range(*session,a[1].integer,(int)a[2].integer,(int)a[3].integer);
    }
    else if(!strcmp(op,"set_vertical")) {
        if(a[2].integer<INT_MIN||a[2].integer>INT_MAX)return cm_host_fail(error,cap,"Neutrino native integer bounds");
        result=neutrino_set_vertical(*session,a[1].integer,(int)a[2].integer);
    }
    else if(!strcmp(op,"set_multi_select")) {
        if(a[2].integer<INT_MIN||a[2].integer>INT_MAX)return cm_host_fail(error,cap,"Neutrino native integer bounds");
        result=neutrino_set_multi_select(*session,a[1].integer,(int)a[2].integer);
    }
    else if(!strcmp(op,"selected_count"))result=neutrino_selected_count(*session,a[1].integer);
    else return cm_host_fail(error,cap,"unknown Neutrino operation");
    if(neutrino_last_error()[0])return cm_host_fail(error,cap,"Neutrino: %s",neutrino_last_error());
    r->integer=result;return 1;
}
