#include <assert.h>
#include "cube_plugin.h"
#include "src/main.c"
static int current,fail;
static int32_t get(uint32_t o) {assert(o==3);return current;}
static int32_t set(uint32_t o,uint32_t v) {assert(o==3);if(fail)return -5;current=v;return 0;}
static void redraw(uint32_t o) {assert(o==3);}
static uint32_t row(uint32_t p,const char*t,const char*v,uint32_t a,uint32_t f) {(void)p;(void)t;(void)v;(void)a;(void)f;return 1;}
int main(void) {
 cube_display_host_v1 h={.calendar={.host={.size=sizeof(h),.abi=1,.owner=3,.redraw=redraw}},.get_screen_flip=get,.set_screen_flip=set};
 assert(cube_plugin.activate(&h.calendar.host)==0);
 cube_ui_v1 ui={.size=sizeof(ui),.abi=1,.owner=3,.row=row};assert(cube_plugin.render(0,&ui)==0);
 assert(cube_plugin.event(0,1)==0 && current==1);assert(cube_plugin.event(0,1)==0 && current==0);
 fail=1;assert(cube_plugin.event(0,1)==0 && current==0 && failed);
 assert(cube_plugin.deactivate()==0);return 0;
}
