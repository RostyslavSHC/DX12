#pragma once

#include "Mesh.h"

class ShaderSobel;

class SobelProcessor : public Mesh
{
public:
    // Constructors/Destructors
    SobelProcessor();
    virtual ~SobelProcessor();

    // Accessors
    Texture* GetTexRenderTarget() { return m_texRenderTarget; }
    D3D12_CPU_DESCRIPTOR_HANDLE GetRTVHandle() { return m_rtvHandle; }

    // Methods
    void Initialize();
    void RenderFighters(IRenderable* _renderable, XMMATRIX _viewProj, D3D12_CPU_DESCRIPTOR_HANDLE _rtvHandle, D3D12_CPU_DESCRIPTOR_HANDLE _dsvHandle);

private:
    // Methods
    void CreateRenderTargetView();

    // Members
    ShaderSobel* m_shader;
    Texture* m_texRenderTarget;
    ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
    D3D12_CPU_DESCRIPTOR_HANDLE m_rtvHandle;
};
