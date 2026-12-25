// Browser stand-in for the parts of sf::Audio this game uses.
#pragma once
#include <SFML/System.hpp>
#include <emscripten.h>
#include <string>

EM_JS(int, webAudioLoad, (const char* path), {
    const name = UTF8ToString(path);
    let data;
    try { data = FS.readFile(name); } catch (e) { return 0; }
    const type = name.endsWith('.ogg') ? 'audio/ogg' : 'audio/wav';
    const a = new Audio(URL.createObjectURL(new Blob([data], { type })));
    Module.sounds = Module.sounds || [];
    return Module.sounds.push(a);
});
EM_JS(void, webAudioPlay, (int id), {
    const a = Module.sounds[id - 1];
    a.wanted = true;
    // Browsers block sound until the player interacts, so retry then.
    a.play().catch(() => addEventListener('pointerdown', () => { if (a.wanted) a.play(); }, { once: true }));
});
EM_JS(void, webAudioPause, (int id, int rewind), {
    const a = Module.sounds[id - 1];
    a.wanted = false;
    a.pause();
    if (rewind) a.currentTime = 0;
});
EM_JS(void, webAudioSet, (int id, float volume, int loop), {
    const a = Module.sounds[id - 1];
    if (volume >= 0) a.volume = Math.min(volume / 100, 1);
    if (loop >= 0) a.loop = !!loop;
});
EM_JS(int, webAudioPlaying, (int id), { return Module.sounds[id - 1].paused ? 0 : 1; });

namespace sf
{
struct SoundSource { enum class Status { Stopped, Paused, Playing }; };

struct SoundBuffer
{
    int id = 0;
    bool loadFromFile(const std::string& file) { id = webAudioLoad(file.c_str()); return id != 0; }
};

class Sound
{
    int id;
public:
    explicit Sound(const SoundBuffer& buffer) : id(buffer.id) {}
    void play() { if (id) webAudioPlay(id); }
    void stop() { if (id) webAudioPause(id, 1); }
    void setVolume(float v) { if (id) webAudioSet(id, v, -1); }
};

class Music
{
    int id = 0;
public:
    ~Music() { stop(); }
    bool openFromFile(const std::string& file) { id = webAudioLoad(file.c_str()); return id != 0; }
    void play() { if (id) webAudioPlay(id); }
    void pause() { if (id) webAudioPause(id, 0); }
    void stop() { if (id) webAudioPause(id, 1); }
    void setVolume(float v) { if (id) webAudioSet(id, v, -1); }
    void setLooping(bool loop) { if (id) webAudioSet(id, -1.f, loop); }
    SoundSource::Status getStatus() const
    {
        return id && webAudioPlaying(id) ? SoundSource::Status::Playing : SoundSource::Status::Stopped;
    }
};
}
