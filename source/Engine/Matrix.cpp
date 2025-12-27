/**
 * \file Matrix.cpp
 * \author Rudy Castan
 * \author Jonathan Holmes
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */

#include "Matrix.hpp"
#include <cmath> 

namespace Math
{
    TransformationMatrix::TransformationMatrix()
    {
        Reset();
    }

    void TransformationMatrix::Reset()
    {

        matrix[0][0] = 1.0; matrix[0][1] = 0.0; matrix[0][2] = 0.0;
        matrix[1][0] = 0.0; matrix[1][1] = 1.0; matrix[1][2] = 0.0;
        matrix[2][0] = 0.0; matrix[2][1] = 0.0; matrix[2][2] = 1.0;
    }

    TransformationMatrix TransformationMatrix::operator*(const TransformationMatrix& m) const
    {
        TransformationMatrix result;

        for (int i = 0; i < 3; ++i) { // result row
            for (int j = 0; j < 3; ++j) { // result col
                result[i][j] = 0.0;
                for (int k = 0; k < 3; ++k) { // sum
                    result[i][j] += matrix[i][k] * m.matrix[k][j];
                }
            } 
        }
        return result;
    }
    
    TransformationMatrix& TransformationMatrix::operator*=(const TransformationMatrix& m)
    {
        *this = *this * m;
        return *this;
    }

    vec2 TransformationMatrix::operator*(const vec2& v) const
    {
        // Treat the vec2 'v' as a homogeneous coordinate (x, y, 1)
        double x = matrix[0][0] * v.x + matrix[0][1] * v.y + matrix[0][2];
        double y = matrix[1][0] * v.x + matrix[1][1] * v.y + matrix[1][2];

        return vec2{x, y};
    }
    
    TranslationMatrix::TranslationMatrix(vec2 translate)
    {
        matrix[0][2] = translate.x;
        matrix[1][2] = translate.y;
    }
    
    TranslationMatrix::TranslationMatrix(ivec2 translate)
    {
        matrix[0][2] = static_cast<double>(translate.x);
        matrix[1][2] = static_cast<double>(translate.y);
    }

    RotationMatrix::RotationMatrix(double theta_in_radians)
    {
        const double cos_theta = std::cos(theta_in_radians);
        const double sin_theta = std::sin(theta_in_radians);
        
        matrix[0][0] = cos_theta;
        matrix[0][1] = -sin_theta;
        matrix[1][0] = sin_theta;
        matrix[1][1] = cos_theta;
    }

    ScaleMatrix::ScaleMatrix(vec2 scale)
    {
        matrix[0][0] = scale.x;
        matrix[1][1] = scale.y;
    }

    ScaleMatrix::ScaleMatrix(double scale)
    {
        matrix[0][0] = scale;
        matrix[1][1] = scale;
    }
}


