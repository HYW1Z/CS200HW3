/**
 * \file NDC.hpp
 * \author Rudy Castan
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */
#pragma once
#include "Engine/Matrix.hpp"
#include "Engine/Vec2.hpp"

namespace CS200
{
    inline Math::TransformationMatrix build_ndc_matrix(Math::ivec2 view_size) noexcept
    {
        // Get the viewport dimensions as floating-point numbers.
        const double width = static_cast<double>(view_size.x);
        const double height = static_cast<double>(view_size.y);

        Math::TransformationMatrix ndc_matrix;

        ndc_matrix[0][0] = 2.0 / width;
        ndc_matrix[0][1] = 0.0;
        ndc_matrix[0][2] = -1.0;

        ndc_matrix[1][0] = 0.0;
        ndc_matrix[1][1] = 2.0 / height;
        ndc_matrix[1][2] = -1.0;

        ndc_matrix[2][0] = 0.0;
        ndc_matrix[2][1] = 0.0;
        ndc_matrix[2][2] = 1.0;

        return ndc_matrix;
    }
}