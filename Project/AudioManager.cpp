// AudioManager.cpp
#include "AudioManager.h"

AudioManager::AudioManager() : device(nullptr), context(nullptr), buffer(0), source(0) {
    device = alcOpenDevice(nullptr);
    if (!device) {
        std::cerr << "Failed to open OpenAL device" << std::endl;
        return;
    }

    context = alcCreateContext(device, nullptr);
    if (!context) {
        std::cerr << "Failed to create OpenAL context" << std::endl;
        alcCloseDevice(device);
        return;
    }

    alcMakeContextCurrent(context);

    // Debug: Print OpenAL version
    const ALchar* version = alGetString(AL_VERSION);
    std::cout << "OpenAL version: " << version << std::endl;
}

AudioManager::~AudioManager() {
    cleanup();
}

bool AudioManager::loadWavFile(const std::string& filename) {
    // Debug: Check if OpenAL context is current
    ALCcontext* currentContext = alcGetCurrentContext();
    if (!currentContext) {
        std::cerr << "OpenAL context is not current!" << std::endl;
        return false;
    }

    // Debug: Print the file path
    std::cout << "Loading audio file: " << filename << std::endl;

    SF_INFO fileInfo;
    SNDFILE* file = sf_open(filename.c_str(), SFM_READ, &fileInfo);
    if (!file) {
        std::cerr << "Failed to open audio file: " << filename << std::endl;
        std::cerr << "Error: " << sf_strerror(nullptr) << std::endl;
        return false;
    }

    // Debug: Print file info
    std::cout << "Channels: " << fileInfo.channels << std::endl;
    std::cout << "Sample Rate: " << fileInfo.samplerate << std::endl;
    std::cout << "Frames: " << fileInfo.frames << std::endl;

    ALsizei numSamples = fileInfo.frames * fileInfo.channels;
    ALsizei sampleRate = fileInfo.samplerate;

    ALshort* samples = new ALshort[numSamples];
    sf_count_t framesRead = sf_read_short(file, samples, numSamples);
    if (framesRead != numSamples) {
        std::cerr << "Failed to read audio data: " << sf_strerror(file) << std::endl;
        sf_close(file);
        delete[] samples;
        return false;
    }
    sf_close(file);

    // Debug: Print OpenAL error (if any)
    ALenum error = alGetError();
    if (error != AL_NO_ERROR) {
        std::cerr << "OpenAL error before buffer creation: " << error << std::endl;
    }

    alGenBuffers(1, &buffer);
    error = alGetError();
    if (error != AL_NO_ERROR) {
        std::cerr << "OpenAL error after buffer creation: " << error << std::endl;
        delete[] samples;
        return false;
    }

    ALenum format = (fileInfo.channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    alBufferData(buffer, format, samples, numSamples * sizeof(ALshort), sampleRate);
    error = alGetError();
    if (error != AL_NO_ERROR) {
        std::cerr << "OpenAL error after buffer data: " << error << std::endl;
        delete[] samples;
        return false;
    }

    delete[] samples;

    // Debug: Print success message
    std::cout << "Audio file loaded successfully!" << std::endl;

    return true;
}

void AudioManager::play() {
    if (source) {
        alSourcePlay(source);
    }
}

void AudioManager::stop() {
    if (source) {
        alSourceStop(source);
    }
}

void AudioManager::cleanup() {
    if (source) {
        alDeleteSources(1, &source);
    }
    if (buffer) {
        alDeleteBuffers(1, &buffer);
    }
    if (context) {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(context);
    }
    if (device) {
        alcCloseDevice(device);
    }
}