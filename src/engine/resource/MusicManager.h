//
// Created by 25738 on 2026/10/25.
//

#ifndef SUNNYLAND_MUSICMANAGER_H
#define SUNNYLAND_MUSICMANAGER_H

#include <SDL3_mixer/SDL_mixer.h>
#include <memory>
#include <string>
#include <unordered_map>

namespace engine::resource {

    class ResourceManager;

    class MusicManager {
        friend ResourceManager;

    private:
        struct AudioDeleter {
            void operator () (MIX_Audio* audio) const {
                if (audio) {
                    MIX_DestroyAudio(audio);
                }
            }
        };

        std::unordered_map<std::string,std::unique_ptr<MIX_Audio,AudioDeleter>> music_;
        std::unordered_map<std::string,std::unique_ptr<MIX_Audio,AudioDeleter>> chunk_;

    public:
        MusicManager();
        ~MusicManager();

        MusicManager(const MusicManager&) = delete;
        MusicManager& operator=(const MusicManager&) = delete;
        MusicManager(const MusicManager&&) = delete;
        MusicManager& operator=(MusicManager&&) = delete;

    private:

        void loadMusic(const std::string& filePath);
        void unloadMusic(const std::string& filePath);
        MIX_Audio* getMusic(const std::string& filePath);
        void loadChunk(const std::string& filePath);
        void unloadChunk(const std::string &filePath);
        MIX_Audio* getChunk(const std::string& filePath);

    };

}



#endif //SUNNYLAND_MUSICMANAGER_H
