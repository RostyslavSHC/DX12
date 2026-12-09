#pragma once

#include "Shader.h"

class ShaderWindow : public Shader
{
public:
    // Constructors/Destructors
    ShaderWindow();

protected:
    // Methods
    virtual void CreatePipelineState() override;
};