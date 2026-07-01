#include <stdlib.h>
#include <stdio.h>
#include <sys/statvfs.h>
#include <disk_utils.h>

int check_disk_space(const char *path)
{
    struct statvfs buf;
    if (statvfs(path, &buf) != 0)
    {
        perror("Erreur lors de la vérification du disque");
        return -1;
    }

        unsigned long long total = buf.f_blocks * buf.f_frsize;
        unsigned long long libre = buf.f_bfree * buf.f_frsize;
        (void)libre;

        printf("Espace total : %llu Go\n" , total / 1024 / 1024 / 1024 );
        printf("Espace libre : %llu Go\n" , libre / 1024 / 1024 / 1024 );
    
    
    return 0;
}
