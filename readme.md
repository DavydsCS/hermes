 # Utilitaire de Transfert de Fichiers Résistant aux Interruptions (C)

Un outil en ligne de commande robuste, performant et modulaire écrit en **C**, conçu pour copier ou transférer de gros fichiers tout en garantissant la sécurité des données grâce à une vérification préalable de l'espace disque et un mécanisme de **reprise automatique après interruption (Resume)**.

## Fonctionnalités

- **Reprise Automatique (Resume)** : En cas d'interruption (panne, coupure, arrêt forcé), relancer le programme reprendra le transfert exactement là où il s'est arrêté, évitant de re-télécharger ou re-copier les données déjà acquises.
- **Vérification Matérielle du Disque** : Utilise l'appel système `statvfs` pour interroger le système de fichiers et s'assurer que l'espace de stockage disponible est suffisant avant d'entamer ou de poursuivre toute écriture.
- **Barre de Progression Dynamique** : Affichage fluide en temps réel dans le terminal indiquant le pourcentage complété, le nombre d'octets copiés et le poids total (`[67%] 9187328 / 137100298 octets`).
- **Sécurisation Atomique** : Le transfert s'effectue dans un fichier temporaire intermédiaire (`train.tmp`). Le fichier n'est renommé avec son extension finale (`.mp4`, `.zip`, etc.) que lorsque l'intégralité des octets a été validée avec succès.
- **Compilation Strict (-Werror)** : Code propre et rigoureux respectant les standards de production les plus stricts (`-Wall -Wextra -Werror`).
- **Compilation** : make clean && make
- **Exécution** : ./file_transfer main.mkv palantir.mkv , j'ai mis un fichier pour le test