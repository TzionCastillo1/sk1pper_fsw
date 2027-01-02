#ifndef LINK_MGR_CMD_H
#define LINK_MGR_CMD_H

#include "link_mgr.h"
#include "cmsis_os.h"

extern const link_mgr_cmd_t lm_cmd_table[];

void lm_cmd_init(osMessageQueueId_t fm_q_handle);

/*-------------Command Handlers---------------*/
void lm_cmd_param_list(mavlink_message_t *msg);
void lm_cmd_param_set(mavlink_message_t *msg);
void lm_cmd_heartbeat(mavlink_message_t *msg);
void lm_handle_cmd_int(mavlink_message_t *msg);
void lm_handle_cmd_long(mavlink_message_t *msg);

#endif /** LINK_MGR_CMD_H */
