#include "fat32.h"
#include "fat_info.h"

uint64_t    get_cluster_offset(uint32_t Vcluster, t_fat_info fat_info, uint32_t *FAT)
{
    
}

void    put_directory_entry(int attribute, uint32_t first_cluster, char *name, uint32_t Vcluster)
{
    t_directory *entry;

    entry = allocate(sizeof(t_directory));
    if (!entry)
    {
        kprint("Echec de la creation de la directory entry\n");
        return ;
    }
    memset(entry, 0, sizeof(t_directory));
    entry->attributes = attribute;
    entry->first_cluster_high = first_cluster >> 16;
    entry->first_cluster_low = first_cluster & 0xFFFF;
    memcpy((char *)entry->name, name, 11);
}

int FAT32_create_file(char *path)
{

}