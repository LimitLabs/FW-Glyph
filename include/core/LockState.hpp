#pragma once

#include "pico/lock_core.h"

// Shared flags protected by the spinlock
// These track whether the configuration has been saved and if we are in config mode
extern volatile bool g_config_saved_flag;
extern volatile bool g_in_config_mode;

// The shared spinlock instance pointer
extern spin_lock_t *g_config_saved_lock;

// Initialization function to safely claim and init the lock
void init_config_saved_lock_once();
