#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <transfer.h>

int start_file_transfer(const char *source_filename , const char *dest_filename)
{

    const char *name_source = source_filename;
    const char *name_dest = dest_filename;
    const char *name_temp = "train.tmp";
    
    FILE *source = fopen(name_source, "rb");
    FILE *temporary = fopen(name_temp, "ab");

    if (!source || !temporary)
    {
        perror("Erreur lors de l'ouverture des fichiers");
        if (source) fclose(source);
        if (temporary) fclose(temporary);
        return 1;
    }

    fseeko(temporary, 0, SEEK_END);
    long long already_copied = ftello(temporary);

    fseeko(source, 0, SEEK_END);
    long long total_weight = ftello(source);


    if (already_copied >= total_weight && total_weight > 0) {
        printf("Le transfert semble déjà complété ou corrompu. Réinitialisation.\n");
        already_copied = 0;
    }

    fseeko(source, already_copied, SEEK_SET);


    size_t buffer_size = 64 * 1024; 
    char *buffer = malloc(buffer_size);
    if (!buffer) {
        perror("Erreur d'allocation mémoire pour le buffer");
        fclose(source);
        fclose(temporary);
        return 1;
    }

    size_t lus;
    long long total_write = already_copied; 

    printf("Téléchargement en cours... (Reprise à %lld octets)\n", already_copied);

    while ((lus = fread(buffer, 1, buffer_size, source)) > 0)
    {
        size_t ecrits = fwrite(buffer, 1, lus, temporary);
        if (ecrits < lus) {
            perror("\nErreur d'écriture (Disque plein ?)");
            break;
        }
        
        total_write += ecrits;
        
        int pourcentage = (int)((total_write * 100) / total_weight);
        printf("\r[%d%%] %lld / %lld octets", pourcentage, total_write, total_weight);
        fflush(stdout);
    }

    free(buffer);
    fclose(source);
    fclose(temporary);

    if (total_write == total_weight)
    {
        if (rename(name_temp, name_dest) == 0)
        {
            printf("\nTransfert terminé avec succès ! \a\n");
        } else
        {
            perror("\nErreur lors du renommage du fichier final");
        }
    } else {
        printf("\nTransfert interrompu. Les données ont été sauvegardées dans %s. Relancez pour reprendre.\n", name_temp);
    }
    
    return 0;
}