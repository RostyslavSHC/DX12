#pragma once

#include "StandardIncludes.h"
#include "ShaderPostProcess.h"

class PostProcessor : public Mesh
{
public:
    // Constructors/Destructors
    PostProcessor();
    virtual ~PostProcessor();

    // Accessors
    void SetTexRenderTarget(Texture* _texture) { m_texRenderTarget = _texture; }
    Texture* GetTexRenderTarget() { return m_texRenderTarget; }
    D3D12_CPU_DESCRIPTOR_HANDLE GetRTVHandle() { return m_rtvHandle; }

    // Methods
    void Initialize();

private:
    // Methods
    void CreateRenderTargetView();

    // Members
    ShaderPostProcess* m_shader;
    Texture* m_texRenderTarget;
    CD3DX12_CPU_DESCRIPTOR_HANDLE m_rtvHandle;
};