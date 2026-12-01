#pragma once

#include "Shader.h"

class ShaderPostProcess : public Shader
{
public:
    // Constructors/Destructors
    ShaderPostProcess();

    // Constant Buffer
    struct alignas(256) CB_PostProcess : ConstantBuffer
    {
    };

    // Methods
    virtual void SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def = EN_PSD_DEFAULT) override;

protected:
    // Methods
    virtual void CreatePipelineState() override;
    virtual void CreateConstantBuffer(UINT64 _bufferSize) override;
};