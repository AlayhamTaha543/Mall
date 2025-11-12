// AudioManager.h
#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <al.h>
#include <alc.h>
#include <sndfile.h>
#include <string>
#include <iostream>


class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    bool loadWavFile(const std::string& filename);
    void play();
    void stop();
    void cleanup();

private:
    ALCdevice* device;
    ALCcontext* context;
    ALuint buffer;
    ALuint source;
};

#endif // AUDIOMANAGER_H