
#include <catch2/catch_test_macros.hpp>

import std;
import sound;
// dependencies:
import sdl_wrapper;

SCENARIO("Sound")
{
    GIVEN("a sound module")
    {
        WHEN("properly instantiated")
        {
            THEN("shouldn't be copyable")
            {
                CHECK(std::is_copy_constructible_v<MoleDemo::SoundManager> == false);
            }
            THEN("its dependencies should work")
            {
                REQUIRE_NOTHROW(std::invoke([&]() { SDL::SDLManager{}; }));
            }
            THEN("it must not throw")
            {
                SDL::SDLManager sdl_manager{};

                REQUIRE_NOTHROW(MoleDemo::SoundManager{ sdl_manager });
            }
        }
        AND_WHEN("put into proper usage")
        {
            SDL::SDLManager sdl_manager{};
            MoleDemo::SoundManager sm{ sdl_manager };

            THEN("it should load mp3 files")
            {
                REQUIRE_NOTHROW(std::invoke([&]() -> void { sm.Load("resources/molelofi.mp3"); }));
            }
            AND_THEN("it should report the right duration")
            {
                CHECK(std::invoke(
                        [&]() -> bool
                        {
                            sm.Load("resources/molelofi.mp3");
                            return sm.GetMusicDuration() == 230;
                        }));
            }
        }
    }
}
