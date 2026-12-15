#pragma once
#include "disk.h"

typedef struct __attribute__((packed))	s_partition
{
	uint8_t		flag;
	uint8_t		start_high_chs;
	uint16_t	start_low_chs;
	uint8_t		partition_type;
	uint8_t		end_high_chs;
	uint16_t	end_low_chs;
	uint32_t	start_lba;
	uint32_t	sec_count;
}	t_partition;

void				put_partitions(t_partition *part);
t_partition	*get_partitions(int disk_num);
t_partition	*create_partition(int disk_num, uint32_t start_lba, uint32_t sec_count, int part_number);
