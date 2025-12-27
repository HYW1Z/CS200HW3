/**
 * \file DemoMyModel.cpp
 * \author Ginam Park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */

#include "DemoMyModel.hpp"
#include "DemoBufferTypes.hpp"
#include "CS200/NDC.hpp"
#include "CS200/Renderer2DUtils.hpp"
#include "Engine/Engine.hpp"
#include "Engine/Window.hpp"
#include "Engine/GameStateManager.hpp"
#include "OpenGL/Buffer.hpp"
#include "OpenGL/GL.hpp"
#include "OpenGL/Shader.hpp"
#include "OpenGL/VertexArray.hpp"
#include <cmath>
#include <filesystem>
#include <imgui.h>

struct VertexPC { float x, y; float r, g, b; };

void DemoMyModel::Load()
{
    using filepath = std::filesystem::path;
    m_shader = OpenGL::CreateShader(filepath{ "Assets/shaders/DemoBufferTypes/villager.vert" }, filepath{ "Assets/shaders/DemoBufferTypes/villager.frag" });
    
    m_uboNDC = OpenGL::CreateBuffer(OpenGL::BufferType::UniformBlocks, sizeof(m_toNDC_data));
    OpenGL::BindUniformBufferToShader(m_shader.Shader, 0, m_uboNDC, "NDC");
    
    initializePalettes();
    createSun();
    createBody();
    createRoof();
    createWindow();
    createWheel();
}

void DemoMyModel::Unload()
{
    OpenGL::DestroyShader(m_shader);
    GL::DeleteBuffers(1, &m_body.vbo);
    GL::DeleteBuffers(1, &m_body.ibo);
    GL::DeleteVertexArrays(1, &m_body.vao);
    GL::DeleteBuffers(1, &m_roof.vbo);
    GL::DeleteVertexArrays(1, &m_roof.vao);
    GL::DeleteBuffers(1, &m_window.vbo);
    GL::DeleteVertexArrays(1, &m_window.vao);
    GL::DeleteBuffers(1, &m_wheel.vbo);
    GL::DeleteVertexArrays(1, &m_wheel.vao);
    GL::DeleteBuffers(1, &m_sun.vbo);
    GL::DeleteVertexArrays(1, &m_sun.vao);
    GL::DeleteBuffers(1, &m_uboNDC);
}

void DemoMyModel::Update()
{
    const auto&       window_size = Engine::GetWindow().GetSize();
    const Math::ivec2 viewport_size{ window_size.x, window_size.y };
    const auto        to_ndc_mat = CS200::build_ndc_matrix(viewport_size);
    const auto        as_3x3     = CS200::Renderer2DUtils::to_opengl_mat3(to_ndc_mat);
    
    for (std::size_t col = 0; col < 3; ++col)
    {
        m_toNDC_data[col * 4 + 0] = as_3x3[col * 3 + 0];
        m_toNDC_data[col * 4 + 1] = as_3x3[col * 3 + 1];
        m_toNDC_data[col * 4 + 2] = as_3x3[col * 3 + 2];
        m_toNDC_data[col * 4 + 3] = 0.0f;
    }
    
    std::span<const std::byte> ubo_data_span(reinterpret_cast<const std::byte*>(m_toNDC_data.data()), sizeof(m_toNDC_data));
    OpenGL::UpdateBufferData(OpenGL::BufferType::UniformBlocks, m_uboNDC, ubo_data_span);
    
    const float time = static_cast<float>(Engine::GetWindowEnvironment().ElapsedTime);
    m_wheelRotation += time * 2.0f;
}

void DemoMyModel::drawObject(const Model& object) const
{
    if (object.vao == 0) return;
    GL::BindVertexArray(object.vao);
    if (object.ibo != 0)
    {
        GL::DrawElements(GL_TRIANGLES, object.index_count, GL_UNSIGNED_INT, nullptr);
    }
    else
    {
        GLenum mode = (&object == &m_sun) ? GL_TRIANGLE_FAN : GL_TRIANGLES;
        GL::DrawArrays(mode, 0, object.index_count);
    }
}


void DemoMyModel::Draw() const
{
    GL::ClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    GL::Clear(GL_COLOR_BUFFER_BIT);
    GL::UseProgram(m_shader.Shader);
    GL::BindBuffer(GL_UNIFORM_BUFFER, m_uboNDC);
    
    // Draw sun
    {
        Math::TransformationMatrix model_mat = Math::TranslationMatrix(m_sunPos) * Math::ScaleMatrix(100.0);
        const auto gl_mat = CS200::Renderer2DUtils::to_opengl_mat3(model_mat);
        GL::UniformMatrix3fv(m_shader.UniformLocations.at("uModel"), 1, GL_FALSE, gl_mat.data());
        drawObject(m_sun);
    }
    
    // Draw car
    {
        Math::TransformationMatrix car_mat = Math::TranslationMatrix(m_carPos) * Math::RotationMatrix(static_cast<double>(m_carRotation)) * Math::ScaleMatrix(m_carScale * 100.0);
        const auto gl_car_mat = CS200::Renderer2DUtils::to_opengl_mat3(car_mat);
        GL::UniformMatrix3fv(m_shader.UniformLocations.at("uModel"), 1, GL_FALSE, gl_car_mat.data());

        drawObject(m_body);
        drawObject(m_roof);
        drawObject(m_window);
        
        // Draw front wheel
        Math::TransformationMatrix front_wheel_mat = car_mat * Math::TranslationMatrix(Math::vec2(0.6, -0.5)) * Math::RotationMatrix(static_cast<double>(m_wheelRotation)) * Math::ScaleMatrix(0.3);
        const auto gl_front_wheel = CS200::Renderer2DUtils::to_opengl_mat3(front_wheel_mat);
        GL::UniformMatrix3fv(m_shader.UniformLocations.at("uModel"), 1, GL_FALSE, gl_front_wheel.data());
        drawObject(m_wheel);
        
        // Draw back wheel
        Math::TransformationMatrix back_wheel_mat = car_mat * Math::TranslationMatrix(Math::vec2(-0.6, -0.5)) * Math::RotationMatrix(static_cast<double>(m_wheelRotation)) * Math::ScaleMatrix(0.3);
        const auto gl_back_wheel = CS200::Renderer2DUtils::to_opengl_mat3(back_wheel_mat);
        GL::UniformMatrix3fv(m_shader.UniformLocations.at("uModel"), 1, GL_FALSE, gl_back_wheel.data());
        drawObject(m_wheel);
    }
    
    GL::BindVertexArray(0);
    GL::UseProgram(0);
}

void DemoMyModel::DrawImGui()
{
    ImGui::Begin("Car Controls");
    ImGui::Text("FPS: %d", Engine::GetWindowEnvironment().FPS);
    ImGui::Separator();
    ImGui::SeparatorText("Transformations");
    
    float pos[2] = { static_cast<float>(m_carPos.x), static_cast<float>(m_carPos.y) };
    if (ImGui::DragFloat2("Position", pos, 1.0f))
    {
        m_carPos.x = static_cast<double>(pos[0]);
        m_carPos.y = static_cast<double>(pos[1]);
    }

    ImGui::SliderAngle("Rotation", &m_carRotation);
    
    float scale[2] = { static_cast<float>(m_carScale.x), static_cast<float>(m_carScale.y) };
    if(ImGui::DragFloat2("Scale", scale, 0.05f, 0.1f, 5.0f))
    {
        m_carScale.x = static_cast<double>(scale[0]);
        m_carScale.y = static_cast<double>(scale[1]);
    }

    ImGui::SeparatorText("Color Palette");
    if (ImGui::BeginCombo("Palette", m_palettes[m_currentPalette].name.c_str()))
    {
        for (size_t i = 0; i < m_palettes.size(); ++i)
        {
            const bool isSelected = (m_currentPalette == i);
            if (ImGui::Selectable(m_palettes[i].name.c_str(), isSelected))
            {
                m_currentPalette = i;
                createBody();
                createRoof();
                createWindow();
                createWheel();
            }
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    
    ImGui::Separator();
    if (ImGui::Button("Switch to Demo"))
    {
        Engine::GetGameStateManager().PopState();
        Engine::GetGameStateManager().PushState<DemoBufferTypes>();
    }
    
    ImGui::End();
}

void DemoMyModel::initializePalettes()
{
    m_palettes.push_back({ "Red Sports", { 0.9f, 0.1f, 0.1f }, { 0.7f, 0.0f, 0.0f }, { 0.3f, 0.3f, 0.3f }, { 0.1f, 0.1f, 0.1f } });
    m_palettes.push_back({ "Blue Classic", { 0.2f, 0.4f, 0.8f }, { 0.1f, 0.2f, 0.5f }, { 0.6f, 0.8f, 0.9f }, { 0.1f, 0.1f, 0.1f } });
    m_palettes.push_back({ "Yellow Taxi", { 1.0f, 0.9f, 0.0f }, { 0.8f, 0.7f, 0.0f }, { 0.9f, 0.9f, 0.9f }, { 0.1f, 0.1f, 0.1f } });
}

void DemoMyModel::createSun()
{
    std::vector<VertexPC> vertices;
    vertices.push_back({0.0f, 0.0f, 1.0f, 0.9f, 0.2f});
    const int segments = 32;
    for (int i = 0; i <= segments; ++i)
    {
        float angle = static_cast<float>(i) * (2.0f * 3.14159f / static_cast<float>(segments));
        vertices.push_back({std::cos(angle), std::sin(angle), 1.0f, 0.8f, 0.0f});
    }
    
    m_sun.vbo = OpenGL::CreateBuffer(OpenGL::BufferType::Vertices, std::as_bytes(std::span{ vertices }));
    const auto layout = OpenGL::VertexBuffer{ m_sun.vbo, {{OpenGL::Attribute::Float2, OpenGL::Attribute::Float3}} };
    m_sun.vao = OpenGL::CreateVertexArrayObject(layout);
    m_sun.index_count = segments + 2;
}

void DemoMyModel::createBody()
{
    const auto& c = m_palettes[m_currentPalette].body;
    const std::vector<VertexPC> vertices = { 
        {-0.8f, 0.0f, c.r, c.g, c.b}, {0.8f, 0.0f, c.r, c.g, c.b}, 
        {0.8f, -0.4f, c.r, c.g, c.b}, {-0.8f, -0.4f, c.r, c.g, c.b} 
    };
    
    if (m_body.vbo == 0) {
        const std::vector<unsigned int> indices  = { 0, 1, 2, 2, 3, 0 };
        m_body.vbo = OpenGL::CreateBuffer(OpenGL::BufferType::Vertices, std::as_bytes(std::span{ vertices }));
        m_body.ibo = OpenGL::CreateBuffer(OpenGL::BufferType::Indices, std::as_bytes(std::span{ indices }));
        const auto layout = OpenGL::VertexBuffer{ m_body.vbo, {{OpenGL::Attribute::Float2, OpenGL::Attribute::Float3}} };
        m_body.vao = OpenGL::CreateVertexArrayObject(layout, m_body.ibo);
        m_body.index_count = 6;
    } else {
        OpenGL::UpdateBufferData(OpenGL::BufferType::Vertices, m_body.vbo, std::as_bytes(std::span{vertices}));
    }
}

void DemoMyModel::createRoof()
{
    const auto& c = m_palettes[m_currentPalette].noseCone;
    const std::vector<VertexPC> vertices = { 
        {-0.5f, 0.0f, c.r, c.g, c.b}, {0.3f, 0.0f, c.r, c.g, c.b},
        {0.5f, 0.4f, c.r, c.g, c.b}, {-0.3f, 0.4f, c.r, c.g, c.b}
    };

    if (m_roof.vbo == 0) {
        const std::vector<unsigned int> indices  = { 0, 1, 2, 2, 3, 0 };
        m_roof.vbo = OpenGL::CreateBuffer(OpenGL::BufferType::Vertices, std::as_bytes(std::span{ vertices }));
        m_roof.ibo = OpenGL::CreateBuffer(OpenGL::BufferType::Indices, std::as_bytes(std::span{ indices }));
        const auto layout = OpenGL::VertexBuffer{ m_roof.vbo, {{OpenGL::Attribute::Float2, OpenGL::Attribute::Float3}} };
        m_roof.vao = OpenGL::CreateVertexArrayObject(layout, m_roof.ibo);
        m_roof.index_count = 6;
    } else {
        OpenGL::UpdateBufferData(OpenGL::BufferType::Vertices, m_roof.vbo, std::as_bytes(std::span{vertices}));
    }
}

void DemoMyModel::createWindow()
{
    const auto& c = m_palettes[m_currentPalette].fins;
    const std::vector<VertexPC> vertices = { 
        {-0.4f, 0.05f, c.r, c.g, c.b}, {0.2f, 0.05f, c.r, c.g, c.b},
        {0.35f, 0.35f, c.r, c.g, c.b}, {-0.25f, 0.35f, c.r, c.g, c.b}
    };

    if (m_window.vbo == 0) {
        const std::vector<unsigned int> indices  = { 0, 1, 2, 2, 3, 0 };
        m_window.vbo = OpenGL::CreateBuffer(OpenGL::BufferType::Vertices, std::as_bytes(std::span{ vertices }));
        m_window.ibo = OpenGL::CreateBuffer(OpenGL::BufferType::Indices, std::as_bytes(std::span{ indices }));
        const auto layout = OpenGL::VertexBuffer{ m_window.vbo, {{OpenGL::Attribute::Float2, OpenGL::Attribute::Float3}} };
        m_window.vao = OpenGL::CreateVertexArrayObject(layout, m_window.ibo);
        m_window.index_count = 6;
    } else {
        OpenGL::UpdateBufferData(OpenGL::BufferType::Vertices, m_window.vbo, std::as_bytes(std::span{vertices}));
    }
}

void DemoMyModel::createWheel()
{
    const auto& c = m_palettes[m_currentPalette].flame;
    std::vector<VertexPC> vertices;
    vertices.push_back({0.0f, 0.0f, c.r, c.g, c.b});
    const int segments = 16;
    for (int i = 0; i <= segments; ++i)
    {
        float angle = static_cast<float>(i) * (2.0f * 3.14159f / static_cast<float>(segments));
        vertices.push_back({std::cos(angle), std::sin(angle), c.r, c.g, c.b});
    }
    
    if (m_wheel.vbo == 0) {
        m_wheel.vbo = OpenGL::CreateBuffer(OpenGL::BufferType::Vertices, std::as_bytes(std::span{ vertices }));
        const auto layout = OpenGL::VertexBuffer{ m_wheel.vbo, {{OpenGL::Attribute::Float2, OpenGL::Attribute::Float3}} };
        m_wheel.vao = OpenGL::CreateVertexArrayObject(layout);
        m_wheel.index_count = segments + 2;
    } else {
        OpenGL::UpdateBufferData(OpenGL::BufferType::Vertices, m_wheel.vbo, std::as_bytes(std::span{vertices}));
    }
}
