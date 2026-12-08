#pragma once

#include "StandardIncludes.h"
#include "ShaderColor.h"
#include "ShaderPhong.h"
#include "Unit.h"

class FinalScene
{
public:
    // Methods
    void Initialize();
    void Render();

private:
    // Methods
    void CreateLargeFighters();
    void CreateTeapot();

    // Members
    ShaderPhong m_shaderPhong;
    ShaderColor m_shaderColor;

    Unit m_largeFighters;
    Unit m_teapot;

    std::vector<IRenderable*> m_renderables;
};