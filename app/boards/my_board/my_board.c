#include <zephyr/init.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(my_board, LOG_LEVEL_INF);

static int my_board_init(void)
{
	LOG_INF("Board Initialized");
	return 0;
}

SYS_INIT(my_board_init, POST_KERNEL, 50);
