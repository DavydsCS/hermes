#include <stdio.h>
#include <transfer.h>
#include <disk_utils.h>


int main(int argc , char *argv[])
{
    if (argc < 3)
    {
        printf("Erreur : Arguments manquants.\n");
        printf("Usage: %s <fichier_source> <fichier_destination>\n", argv[0]);
        printf("Exemple: %s main.mp4 destination.mp4\n", argv[0]);
        return 1;
    }
    
    printf("\nReady for the files transfer\n");

    int checking = check_disk_space("."); 


    if (checking != 0) {
        printf("Impossible de continuer : problème avec l'espace disque.\n");
        return 1; 
    }
    int retour = start_file_transfer(argv[1] , argv[2]);

    if (retour != 0)
    {
        printf("\nThe transfer failed\n");
    }
    


    

    return 0;
}
