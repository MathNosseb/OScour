#pragma once
#include "../../sys/struct.h"
#include "../disk.h"

//uniquement pour ecrire ou calculer
//sinon lire get_part_info()
#define RESERVED_SECTOR 	32
#define SECTORS_PER_CLUSTER	8

#define END_OF_FILE	0x0FFFFFFF

#define ATTR_READ_ONLY	0x01
#define ATTR_HIDDEN		0x02
#define ATTR_SYSTEM		0x04
#define ATTR_VOLUME_ID	0x08
#define ATTR_DIRECTORY	0x10
#define ATTR_ARCHIVE	0x20
#define ATTR_LFN		0x0F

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

t_partition	*create_fat32_partition(int disk_num);

uint32_t	find_free_cluster(t_partition *part, int disk_number);

