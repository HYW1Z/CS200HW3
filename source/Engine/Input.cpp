/*! @file Input.cpp
    @author Rudy Castan
    @author Jonathan Holmes
    @author Ginam park
    @course CS200 Computer Graphics I
    @date 2025/
    @brief Implementation of the Input class for handling keyboard states.
*/
#include "Input.hpp"
#include <SDL.h>
#include <array> 


namespace CS230
{
    static std::array<bool, static_cast<std::size_t>(Input::Keys::Count)> currentKeys;
    static std::array<bool, static_cast<std::size_t>(Input::Keys::Count)> previousKeys;
    
    SDL_Scancode convert_cs230_to_sdl(Input::Keys cs230_key);

  
    void Input::Init()
    {
        previousKeys.fill(false);
        currentKeys.fill(false);
    }


    void Input::Update()
    {
        
        previousKeys = currentKeys;

       
        const Uint8* keyboard_state = SDL_GetKeyboardState(nullptr);

      
        for (Keys key = Keys::A; key != Keys::Count; ++key)
        {
            const SDL_Scancode scancode = convert_cs230_to_sdl(key);
            if (scancode != SDL_SCANCODE_UNKNOWN)
            {
               
                currentKeys[static_cast<std::size_t>(key)] = (keyboard_state[scancode] == 1);
            }
        }
    }

  
    void Input::SetKeyDown(Keys key, bool is_pressed)
    {
        currentKeys[static_cast<std::size_t>(key)] = is_pressed;
    }

   
    bool Input::KeyDown(Keys key) const
    {
        return currentKeys[static_cast<std::size_t>(key)];
    }

   
    bool Input::KeyJustPressed(Keys key) const
    {
        const std::size_t index = static_cast<std::size_t>(key);
        return currentKeys[index] && !previousKeys[index];
    }

 
    bool Input::KeyJustReleased(Keys key) const
    {
        const std::size_t index = static_cast<std::size_t>(key);
        return !currentKeys[index] && previousKeys[index];
    }

  
    SDL_Scancode convert_cs230_to_sdl(Input::Keys cs230_key)
    {
        switch (cs230_key)
        {
            case Input::Keys::A: return SDL_SCANCODE_A;
            case Input::Keys::B: return SDL_SCANCODE_B;
            case Input::Keys::C: return SDL_SCANCODE_C;
            case Input::Keys::D: return SDL_SCANCODE_D;
            case Input::Keys::E: return SDL_SCANCODE_E;
            case Input::Keys::F: return SDL_SCANCODE_F;
            case Input::Keys::G: return SDL_SCANCODE_G;
            case Input::Keys::H: return SDL_SCANCODE_H;
            case Input::Keys::I: return SDL_SCANCODE_I;
            case Input::Keys::J: return SDL_SCANCODE_J;
            case Input::Keys::K: return SDL_SCANCODE_K;
            case Input::Keys::L: return SDL_SCANCODE_L;
            case Input::Keys::M: return SDL_SCANCODE_M;
            case Input::Keys::N: return SDL_SCANCODE_N;
            case Input::Keys::O: return SDL_SCANCODE_O;
            case Input::Keys::P: return SDL_SCANCODE_P;
            case Input::Keys::Q: return SDL_SCANCODE_Q;
            case Input::Keys::R: return SDL_SCANCODE_R;
            case Input::Keys::S: return SDL_SCANCODE_S;
            case Input::Keys::T: return SDL_SCANCODE_T;
            case Input::Keys::U: return SDL_SCANCODE_U;
            case Input::Keys::V: return SDL_SCANCODE_V;
            case Input::Keys::W: return SDL_SCANCODE_W;
            case Input::Keys::X: return SDL_SCANCODE_X;
            case Input::Keys::Y: return SDL_SCANCODE_Y;
            case Input::Keys::Z: return SDL_SCANCODE_Z;
            case Input::Keys::Space: return SDL_SCANCODE_SPACE;
            case Input::Keys::Enter: return SDL_SCANCODE_RETURN;
            case Input::Keys::Left: return SDL_SCANCODE_LEFT;
            case Input::Keys::Up: return SDL_SCANCODE_UP;
            case Input::Keys::Right: return SDL_SCANCODE_RIGHT;
            case Input::Keys::Down: return SDL_SCANCODE_DOWN;
            case Input::Keys::Escape: return SDL_SCANCODE_ESCAPE;
            case Input::Keys::Tab: return SDL_SCANCODE_TAB;
            default: return SDL_SCANCODE_UNKNOWN;
        }
    }
}
