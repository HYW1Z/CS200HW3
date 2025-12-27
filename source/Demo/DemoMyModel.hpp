/**
 * \file DemoMyModel.hpp
 * \author Ginam Park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */
#pragma once
#include "Engine/GameState.hpp"
#include "Engine/Matrix.hpp"
#include "Engine/Vec2.hpp"
#include "OpenGL/Handle.hpp"
#include "OpenGL/Shader.hpp"
#include <array>
#include <string>
#include <vector>


struct ColorRGB
{
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
};
struct ColorPalette
{
    std::string name;
    ColorRGB    body;
    ColorRGB    noseCone;
    ColorRGB    fins;
    ColorRGB    flame;
};

namespace OpenGL
{
    using BufferHandle      = Handle;
    using VertexArrayHandle = Handle;
}

class DemoMyModel final : public CS230::GameState
{
public:
    void          Load() override;
    void          Unload() override;
    void          Update() override;
    void          Draw() const override;
    void          DrawImGui() override;
    gsl::czstring GetName() const override { return "My Dynamic Car"; }

    DemoMyModel()           = default;
    ~DemoMyModel() override = default;

private:

    struct Model
    {
        OpenGL::BufferHandle      vbo = 0;
        OpenGL::BufferHandle      ibo = 0;
        GLsizei                   index_count = 0;
        OpenGL::VertexArrayHandle vao = 0;
    };

    Math::vec2 m_carPos{ 640.0, 360.0 };
    float      m_carRotation = 0.0f;
    Math::vec2 m_carScale{ 1.0, 1.0 };
    float      m_wheelRotation = 0.0f;

    Math::vec2 m_sunPos{ 1000.0, 600.0 };

    OpenGL::CompiledShader m_shader{};
    
    Model m_body{}, m_roof{}, m_window{}, m_wheel{}, m_sun{};

    std::vector<ColorPalette> m_palettes;
    size_t                    m_currentPalette = 0;

    OpenGL::BufferHandle  m_uboNDC = 0;
    std::array<float, 12> m_toNDC_data{};

private:

    void createBody();
    void createRoof();
    void createWindow();
    void createWheel();
    void createSun();
    void initializePalettes();
    
    void drawObject(const Model& object) const;
};