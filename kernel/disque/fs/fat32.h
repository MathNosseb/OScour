#pragma once
#include "../../sys/struct.h"
#include "../disk.h"

#define SECTORS_PER_CLUSTER 8
#define RESERVED_SECTOR 32

void	create_fat32_partition(int disk_num);