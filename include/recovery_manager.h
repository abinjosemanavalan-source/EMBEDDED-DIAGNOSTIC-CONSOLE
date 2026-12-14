
#ifndef RECOVERY_MANAGER_H
#define RECOVERY_MANAGER_H

#include <stdbool.h>

void recovery_manager_init(void);

/* Called after every diagnostic scan */
void recovery_manager_auto_recover(void);

/* Called when the user requests manual recovery */
bool recovery_manager_manual_recover(void);

#endif
