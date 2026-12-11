/* SPDX-License-Identifier: Apache-2.0 */
#include "cube_plugin.h"
static const cube_display_host_v1 *api;
static int failed;
static int32_t activate(const cube_host_v1 *host) {
  if (!host || host->abi!=CUBE_ABI_V1 || host->size<sizeof(cube_display_host_v1)) return -71;
  api=(const cube_display_host_v1*)host;failed=0;return 0;
}
static int32_t deactivate(void) {api=NULL;return 0;}
static const char *title(uint32_t page) {(void)page;return "屏幕翻转";}
static int32_t render(uint32_t page,const cube_ui_v1 *ui) {
  if (!api || page || !ui || ui->abi!=CUBE_ABI_V1 || !ui->row) return -22;
  if (ui->size>=sizeof(cube_page_layout_ui_v1)) ((const cube_page_layout_ui_v1*)ui)->configure_page(ui->owner,2,2);
  int value=api->get_screen_flip(ui->owner);
  ui->row(ui->parent,"屏幕翻转",NULL,value>=0?1:0,CUBE_ROW_SWITCH|(value==1?CUBE_ROW_CHECKED:0)|(value<0?CUBE_ROW_INFO:0));
  if (value<0 || failed) ui->row(ui->parent,value<0?"读取失败":"设置失败","请重试",0,CUBE_ROW_INFO);
  return 0;
}
static int32_t event(uint32_t page,uint32_t action) {
  if (!api || page || action!=1) return -22;
  int value=api->get_screen_flip(api->calendar.host.owner);if (value<0) return value;
  failed=api->set_screen_flip(api->calendar.host.owner,!value)<0;
  api->calendar.host.redraw(api->calendar.host.owner);return 0;
}
const cube_plugin_v1 cube_plugin={.size=sizeof(cube_plugin_v1),.magic=CUBE_DESCRIPTOR_MAGIC,.abi=CUBE_ABI_V1,.id="screen_flip",.page_count=1,
 .activate=activate,.deactivate=deactivate,.title=title,.render=render,.event=event};
