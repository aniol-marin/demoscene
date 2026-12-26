module;

#include "SDL3/SDL.h"
#include "SDL3_mixer/SDL_mixer.h"

module sdl_wrapper;

import std;
import definitions;

using namespace mole_def;

namespace SDL
{
    void SDLManager::Load(std::filesystem::path const& path)
    {
        std::filesystem::path full_path{ std::filesystem::current_path() / path };
        audio = MIX_LoadAudio(mixer, full_path.display_string().c_str(), false);

        if (!audio)
        {
            std::cerr << "[ERROR] failed to load audio at [" << full_path.display_string() << "]\n";
            throw std::exception{};
        }
        else if (MIX_SetTrackAudio(track, audio))
        {
            std::cerr << "[ERROR] failed to enqueue audio at [" << full_path.display_string() << "]\n";
            throw std::exception{};
        }
    }

    void SDLManager::Play()
    {
        MIX_PlayTrack(track, 0);
    }

    void SDLManager::Stop()
    {
        MIX_StopTrack(track, 0);
    }

    seconds SDLManager::GetMusicDuration()
    {
        auto samples{ MIX_GetAudioDuration(audio) };
        auto ms_i64{ MIX_AudioFramesToMS(audio, samples) /* / 1000*/ };
        auto seconds_i64{ ms_i64 / 1000 };
        return static_cast<seconds>(seconds_i64);
    }

    bool SDLManager::Init(const Screen& screen)
    {
        m_screen = screen;

        if (SDL_InitSubSystem(SDL_INIT_VIDEO))
        {
            window = SDL_CreateWindow("Mole Demo", screen.w, screen.h, SDL_WINDOW_KEYBOARD_GRABBED);
            surface = SDL_GetWindowSurface(window);
            initialized = surface != nullptr;
        }

        initialized &= SDL_Init(SDL_INIT_AUDIO);
        initialized &= SDL_InitSubSystem(SDL_INIT_AUDIO);
        initialized &= MIX_Init();

        mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
        initialized &= mixer != nullptr;

        return initialized;
    }

    void SDLManager::Finalize()
    {
        if (initialized)
        {
            MIX_Quit();
            SDL_DestroyWindow(window);
            SDL_Quit();
        }

        initialized = false;
    }

    ProgramStatus SDLManager::PollSDLEvents()
    {
        SDL_Event events{};

        ProgramStatus status{ ProgramStatus::RUNNING };

        while (SDL_PollEvent(&events))
        {
            if (events.type == SDL_EVENT_KEY_DOWN && events.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                status = ProgramStatus::TERMINATE_OK;
            }
            // User requests quit
            else if (events.type == SDL_EVENT_QUIT)
            {
                status = ProgramStatus::TERMINATE_OK;
            }
        }

        return status;
    }

    void SDLManager::LockSurface()
    {
        if (!initialized)
        {
            mole::raise_dev("trying to lock uninitialized SDL surface");
        }

        SDL_LockSurface(surface);
        locked = true;
    }

    void SDLManager::UnlockSurface()
    {
        if (!initialized)
        {
            throw std::exception{};
        }

        SDL_UnlockSurface(surface);
        locked = false;
    }

    void SDLManager::UpdateSurface()
    {
        if (!initialized)
        {
            throw std::exception{};
        }

        if (!locked)
        {
            throw std::exception();
        }

        SDL_UpdateWindowSurface(window);
    }

    SDLManager::pixel& SDLManager::getPixel(offset x, offset y)
    {
        if (!initialized)
        {
            throw std::exception{};
        }
        if (m_screen.w <= x || m_screen.h <= y)
        {
            throw std::exception{};
        }

        return *reinterpret_cast<std::uint32_t*>((std::uint8_t*) surface->pixels + y * surface->pitch +
                                                 x * SDL_BYTESPERPIXEL(surface->format));
    }

    void SDLManager::PutPixel(const offset x, const offset y, const pixel rgba)
    {
        if (!initialized)
        {
            throw std::exception{};
        }
        if (m_screen.w <= x || m_screen.h <= y)
        {
            throw std::exception{};
        }

        pixel& pixel = getPixel(x, y);
        pixel = rgba;
    }
}
