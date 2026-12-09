#pragma once
#include "../../sys/struct.h"
#include "../disk.h"

//uniquement pour ecrire ou calculer
//sinon lire get_part_info()
#define RESERVED_SECTOR 32
#define SECTORS_PER_CLUSTER 8

#define END_OF_FILE 0x0FFFFFFF

typedef struct __attribute__((packed))	s_fat_directory_entry
{
	uint8_t		name[11];
	uint8_t		attributes;
	uint8_t		nt_reserved;
	uint8_t		creation_time_tenth;
	uint16_t	creation_time;
	uint16_t	creation_date;
	uint16_t	last_access_date;
	uint16_t	first_cluster_high;//addresse virtuelle
	uint16_t	write_time;
	uint16_t	write_date;
	uint16_t	first_cluster_low;//addresse virtuelle
	uint32_t	file_size;
}	t_directory;

void		create_fat32_partition(int disk_num);

