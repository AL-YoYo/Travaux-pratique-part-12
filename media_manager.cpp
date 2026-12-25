#include "media_manager.h"
#include <iostream>
#include <algorithm>

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <QMediaPlayer>
#include <QAudioOutput>


using namespace std;

int MediaManager::volumeGlobal = 100;

static bool estLienWeb(const string& chemin) {
    return chemin.rfind("http://", 0) == 0 || chemin.rfind("https://", 0) == 0;
}

bool MediaManager::fichierExiste(const string& chemin) {
    if (chemin.empty()) return false;
    if (estLienWeb(chemin)) return true;

    QFileInfo info(QString::fromStdString(chemin));
    return info.exists() && info.isFile();
}
class FenetreImage : public QWidget {
private:
    QPixmap imageOriginale;
    QLabel* labelImage;

    void ajusterImage() {
        if (!imageOriginale.isNull() && labelImage != nullptr) {
            labelImage->setPixmap(
                imageOriginale.scaled(labelImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)
            );
        }
    }

public:
    FenetreImage(const QPixmap& pixmap, const string& titre, QWidget* parent = nullptr)
        : QWidget(parent), imageOriginale(pixmap) {
        setWindowTitle(QString::fromStdString("Couverture - " + titre + " [F11: Plein ecran | Echap: Retour]"));
        setStyleSheet("background-color: #121212;"); // Fond sombre propre en plein ecran

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(10, 10, 10, 10);

        labelImage = new QLabel(this);
        labelImage->setAlignment(Qt::AlignCenter);
        labelImage->setMinimumSize(200, 300);
        layout->addWidget(labelImage);

        resize(450, 650);
        ajusterImage();
    }

protected:
    // Recalcule la disposition de l'image lorsque la taille de fenetre change
    void resizeEvent(QResizeEvent* event) override {
        QWidget::resizeEvent(event);
        ajusterImage();
    }

    // Gestion des touches F11 et Echap tout en conservant l'etat de l'image
    void keyPressEvent(QKeyEvent* event) override {
        if (event->key() == Qt::Key_F11) {
            if (isFullScreen()) {
                showNormal();
            } else {
                showFullScreen();
            }
        } else if (event->key() == Qt::Key_Escape) {
            if (isFullScreen()) {
                showNormal(); // Revient au mode fenetre
            } else {
                close();      // Ferme le panneau secondaire et revient au menu
            }
        } else {
            QWidget::keyPressEvent(event);
        }
    }
};

void MediaManager::afficherCouverture(const string& cheminImage, const string& titreManga) {
    QFileInfo info(QString::fromStdString(cheminImage));
    if (!fichierExiste(cheminImage)) {
        cout << "Erreur : le fichier image est introuvable.\n";
        cout << "Chemin recherche : " << info.absoluteFilePath().toStdString() << "\n";
        return;
    }

    QPixmap pixmap(QString::fromStdString(cheminImage));
    if (pixmap.isNull()) {
        cout << "Erreur : impossible de lire le fichier image.\n";
        return;
    }

    FenetreImage fenetre(pixmap, titreManga);
    fenetre.show();

    cout << "Fenetre ouverte (F11 : Plein ecran | Echap : Fenetre / Fermer)...\n";
    qApp->exec();
}

void MediaManager::lireBandeAnnonce(const string& cheminOuLienVideo) {
    if (!fichierExiste(cheminOuLienVideo)) {
        cout << "Erreur : aucun lien YouTube ou fichier video valide (" << cheminOuLienVideo << ").\n";
        return;
    }

    if (estLienWeb(cheminOuLienVideo)) {
        cout << "Ouverture de la bande-annonce YouTube dans votre navigateur...\n";
        QDesktopServices::openUrl(QUrl(QString::fromStdString(cheminOuLienVideo)));
    } else {
        QString cheminAbsolu = QFileInfo(QString::fromStdString(cheminOuLienVideo)).absoluteFilePath();
        cout << "Ouverture de la video locale dans le lecteur Windows...\n";
        QDesktopServices::openUrl(QUrl::fromLocalFile(cheminAbsolu));
    }
}

int MediaManager::getVolumeGlobal() {
    return volumeGlobal;
}

void MediaManager::setVolumeGlobal(int nouveauVolume) {
    if (nouveauVolume < 0 || nouveauVolume > 100) {
        cout << "Erreur : le volume doit etre compris entre 0 et 100.\n";
        return;
    }
    volumeGlobal = nouveauVolume;
    cout << "Volume global regle sur " << volumeGlobal << "%.\n";
}

void MediaManager::gererAudioPiste(AudioInfo& audio, const string& titreManga) {
    if (audio.file.empty()) {
        cout << "Aucune piste audio associee a ce manga.\n";
        return;
    }

    QMediaPlayer player;
    QAudioOutput audioOutput;
    player.setAudioOutput(&audioOutput);

    auto appliquerVolume = [&]() {
        float volumeReel = (volumeGlobal / 100.0f) * (audio.volume / 100.0f);
        audioOutput.setVolume(volumeReel);
    };

    bool fichierCharge = false;
    if (fichierExiste(audio.file)) {
        QString cheminAbsolu = QFileInfo(QString::fromStdString(audio.file)).absoluteFilePath();
        player.setSource(QUrl::fromLocalFile(cheminAbsolu));
        fichierCharge = true;
    } else {
        cout << "Attention : fichier audio introuvable (" << audio.file << ").\n";
    }

    int choix = -1;
    while (choix != 0) {
        qApp->processEvents();

        if (player.error() != QMediaPlayer::NoError) {
            cout << "Erreur lecteur audio : fichier illisible ou format non supporte.\n";
            fichierCharge = false;
        }

        cout << "\n--- LECTEUR AUDIO : " << titreManga << " ---\n"
             << "Etat piste    : " << (audio.enabled ? "ACTIVEE" : "DESACTIVEE") << "\n"
             << "Volume piste  : " << audio.volume << "% | Volume global : " << volumeGlobal << "%\n"
             << "1. Activer / Desactiver la piste\n"
             << "2. Lecture\n"
             << "3. Pause\n"
             << "4. Reprise\n"
             << "5. Arret\n"
             << "6. Modifier le volume de la piste (0-100)\n"
             << "0. Retour\n";

        cout << "Votre choix : ";
        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore(10000, '\n');

        if (choix == 1) {
            audio.enabled = !audio.enabled;
            if (!audio.enabled) player.stop();
            cout << "Piste desormais " << (audio.enabled ? "ACTIVEE.\n" : "DESACTIVEE.\n");
        } 
        else if (choix == 2) {
            if (!audio.enabled) {
                cout << "Impossible : la piste est desactivee. Activez-la d'abord (option 1).\n";
            } else if (!fichierCharge) {
                cout << "Impossible : fichier audio absent ou illisible.\n";
            } else {
                appliquerVolume();
                player.setPosition(0);
                player.play();
                cout << "Lecture en cours...\n";
            }
        } 
        else if (choix == 3) {
            if (player.playbackState() == QMediaPlayer::PlayingState) {
                player.pause();
                cout << "Lecture en pause.\n";
            } else {
                cout << "Aucune lecture en cours.\n";
            }
        } 
        else if (choix == 4) {
            if (audio.enabled && player.playbackState() == QMediaPlayer::PausedState) {
                appliquerVolume();
                player.play();
                cout << "Reprise de la lecture.\n";
            } else {
                cout << "La piste n'est pas en pause.\n";
            }
        } 
        else if (choix == 5) {
            player.stop();
            cout << "Lecture arretee.\n";
        } 
        else if (choix == 6) {
            int vol;
            cout << "Nouveau volume de la piste (0 a 100) : ";
            if (cin >> vol && vol >= 0 && vol <= 100) {
                audio.volume = vol;
                appliquerVolume();
                cout << "Volume de la piste regle sur " << audio.volume << "%.\n";
            } else {
                cout << "Erreur : valeur invalide. Le volume doit etre entre 0 et 100.\n";
                cin.clear();
            }
            cin.ignore(10000, '\n');
        } 
        else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    }
    player.stop();
}
