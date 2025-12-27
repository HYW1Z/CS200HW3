/**
 * \file
 * \author Rudy Castan
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */
#include "VertexArray.hpp"
#include "GL.hpp"

namespace OpenGL
{
    VertexArrayHandle CreateVertexArrayObject(std::initializer_list<VertexBuffer> vertices, BufferHandle index_buffer)
    {
        VertexArrayHandle vao{};

        GL::GenVertexArrays(1, &vao);
        GL::BindVertexArray(vao);

        GLuint attribute_index = 0;

        for (const auto& [buffer_handle, buffer_layout] : vertices)
        {
            GL::BindBuffer(GL_ARRAY_BUFFER, buffer_handle);

            GLsizei stride = 0;
            for (const auto& attr_type : buffer_layout.Attributes)
            {
                stride += attr_type.SizeBytes;
            }

            GLintptr offset = static_cast<GLintptr>(buffer_layout.BufferStartingByteOffset);

            for (Attribute::Type attr_type : buffer_layout.Attributes)
            {
                if (attr_type == Attribute::None)
                {
                    continue;
                }

                GL::EnableVertexAttribArray(attribute_index);

                const GLenum    gl_type         = attr_type.GLType;
                const GLint     component_count = attr_type.ComponentCount;
                const GLboolean normalized      = attr_type.Normalize;
                const bool      is_integer      = attr_type.IntAttribute;
                const GLuint    divisor         = attr_type.Divisor;

                if (is_integer)
                {
                    GL::VertexAttribIPointer(attribute_index, component_count, gl_type, stride, reinterpret_cast<const GLvoid*>(offset));
                }
                else
                {
                    GL::VertexAttribPointer(attribute_index, component_count, gl_type, normalized, stride, reinterpret_cast<const GLvoid*>(offset));
                }

                GL::VertexAttribDivisor(attribute_index, divisor);

                attribute_index++;

                offset += attr_type.SizeBytes;
            }
        }

        if (index_buffer != 0)
        {
            GL::BindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
        }

        GL::BindVertexArray(0);

        return vao;
    }

    VertexArrayHandle CreateVertexArrayObject(VertexBuffer vertices, BufferHandle index_buffer)
    {
        return CreateVertexArrayObject({ vertices }, index_buffer);
    }
}
