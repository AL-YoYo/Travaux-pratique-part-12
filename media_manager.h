#ifndef MEDIA_MANAGER_H
#define MEDIA_MANAGER_H

#include <string>
#include "manga.h"

class MediaManager {
private:
    static int volumeGlobal;

public:
    static bool fichierExiste(const std::string& chemin);
    static void afficherCouverture(const std::string& cheminImage, const std::string& titreManga);
    static void lireBandeAnnonce(const std::string& cheminOuLienVideo);

    // Gestion Audio
    static int getVolumeGlobal();
    static void setVolumeGlobal(int nouveauVolume);
    static void gererAudioPiste(AudioInfo& audio, const std::string& titreManga);
};

#endif
