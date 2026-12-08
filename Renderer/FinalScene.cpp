#include "FinalScene.h"
#include "Renderer.h"
#include "WindowController.h"

namespace
{
    constexpr float LARGE_FIGHTER_SCALE = 0.00052f;

    const XMFLOAT3 LARGE_FIGHTER_HOME_POSITIONS[] =
    {
        { -1.02f,  0.40f, 0.0f }, // Upper left
        { 1.02f,  0.40f, 0.0f }, // Upper right
        { -1.02f, -0.46f, 0.0f }, // Lower left
        { 1.02f, -0.46f, 0.0f }  // Lower right
    };
}

void FinalScene::Initialize()
{
    m_shaderPhong.Initialize();
    m_shaderColor.Initialize();

    CreateLargeFighters();
    CreateTeapot();
}

void FinalScene::CreateLargeFighters()
{
    std::vector<InstanceData> instances;

    for (const XMFLOAT3& position : LARGE_FIGHTER_HOME_POSITIONS)
    {
        XMMATRIX world =
            XMMatrixScaling(
                LARGE_FIGHTER_SCALE,
                LARGE_FIGHTER_SCALE,
                LARGE_FIGHTER_SCALE) *
            XMMatrixTranslation(position.x, position.y, position.z);

        XMVECTOR determinant;
        XMMATRIX inverseWorld = XMMatrixInverse(&determinant, world);

        InstanceData instance = {};
        XMStoreFloat4x4(&instance.world, XMMatrixTranspose(world));
        XMStoreFloat4x4(&instance.invWorld, XMMatrixTranspose(inverseWorld));

        instances.push_back(instance);
    }

    m_largeFighters.Initialize(
        "..\\Assets\\Models\\Fighter.obj",
        &m_shaderPhong,
        &instances);

    m_renderables.push_back(&m_largeFighters);
}

void FinalScene::CreateTeapot()
{
    m_teapot.Initialize(
        "..\\Assets\\Models\\Teapot.obj",
        &m_shaderColor);

    m_teapot.SetPosition(XMFLOAT3(0.0f, 0.96f, -1.0f));
    m_teapot.SetScale(XMFLOAT3(0.0022f, 0.0022f, 0.0022f));

    m_renderables.push_back(&m_teapot);
}

void FinalScene::Render()
{
    m_shaderPhong.ResetCurrentObjectIndex();
    m_shaderColor.ResetCurrentObjectIndex();

    Renderer::GetInstance().Render(
        m_renderables,
        Camera::Current()->GetViewProjection());
}
