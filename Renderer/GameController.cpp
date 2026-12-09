#include "GameController.h"
#include "Renderer.h"
#include "ToolsController.h"
#include "Unit.h"
#include "ShaderPhong.h"
#include "ShaderColor.h"
#include "SobelProcessor.h"

GameController::GameController()
{
    m_windowC = nullptr;
    m_renderer = nullptr;
    // m_camera = nullptr;
    m_toolsC = nullptr;
    m_smallFighters = nullptr;
    m_largeFighters = nullptr;
    // m_selectedFighterIndex = -1; ----------------------------------------------------------
    m_selectedFighterIndex = 0;
}

GameController::~GameController()
{
}

void GameController::Initialize(HINSTANCE _hInstance, int _nShowCmd)
{
    m_windowC = &WindowController::GetInstance();
    // m_windowC->Create(_hInstance, _nShowCmd, WindowMode::WINDOWED);
    m_windowC->Create(_hInstance, _nShowCmd, WindowMode::WINDOWED_BORDERLESS_FULLSCREEN);
    // cout << "Render width: " << m_windowC->GetWindowWidth() << endl;
    // cout << "Render height: " << m_windowC->GetWindowHeight() << endl;




    m_renderer = &Renderer::GetInstance();
    m_renderer->ConfigurePipeline(false, m_windowC->GetHWND(), m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight());
    FontController::GetInstance().Initialize(m_renderer->GetDevice().Get(), m_renderer->GetCommands(), m_renderer->GetRenderTargets(), Renderer::GetSwapChainCount());
    
    Camera::SetCurrent(new Camera(m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight())); // Create the camera
    m_toolsC = &ToolsController::GetInstance();
    m_toolsC->LoadToolsLibrary();
    srand(0); // Seed the random number generator with a fixed value for reproducibility
}

float GameController::RndF(float _min, float _max)
{
    static std::random_device rd; // Provides a non-deterministic seed source
    static std::mt19937 engine(rd()); // Standard Mersenne Twister 19937 generator
    // static std::uniform_real_distribution<float> distribution(_min, _max);
    std::uniform_real_distribution<float> distribution(_min, _max);

    return distribution(engine);
}

double GameController::GetTime()
{
    static LARGE_INTEGER frequency;
    static BOOL useHighRes = QueryPerformanceFrequency(&frequency);

    LARGE_INTEGER currentTime;
    QueryPerformanceCounter(&currentTime);
    return (double)(currentTime.QuadPart) / (double)frequency.QuadPart;
}









void GameController::SceneInitialize(vector<IRenderable*>& _units, ShaderColor* _shaderColor, ShaderPhong* _shaderPhong)
// void GameController::SceneInitialize(vector<IRenderable*>& _units, ShaderColor* _shaderColor, ShaderPhong* _shaderPhong, ShaderSobel* _shaderSobel)
{
    Unit* light = new Unit();
    light->Initialize("..\\Assets\\Models\\Teapot.obj", _shaderColor);
    // light->SetPosition(XMFLOAT3(0.0f, 0.5f, -2.5f));
    // light->SetScale(XMFLOAT3(0.005f, 0.005f, 0.005f));
    light->SetPosition(XMFLOAT3(0.0f, 1.0f, -2.5f));
    // light->SetScale(XMFLOAT3(0.0005f, 0.0005f, 0.0005f));
    light->SetScale(XMFLOAT3(0.0005f, 0.0005f, 0.0005f));
    _units.push_back(light);

    // vector<InstanceData> instances;

    /*
    XMFLOAT3 positions[4] =
    {
        *
        { -1.0f, 0.0f, 0.7f },
        { 1.0f, 0.0f, 0.7f },
        { -1.0f, 0.0f, -0.7f },
        { 1.0f, 0.0f, -0.7f }
        *
        { -0.9f,  0.55f, -0.40f },
        { 0.9f,  0.55f, -0.40f },
        { -0.9f, -0.35f, -0.30f },
        { 0.9f, -0.35f, -0.30f }
    };
    */

    m_largeFighterPositions[0] = { -0.9f,  0.55f, -0.40f };
    m_largeFighterPositions[1] = { 0.9f,  0.55f, -0.40f };
    m_largeFighterPositions[2] = { -0.9f, -0.35f, -0.30f };
    m_largeFighterPositions[3] = { 0.9f, -0.35f, -0.30f };

    for (int count = 0; count < 4; count++)
    {
        m_largeFighterOriginalPositions[count] = m_largeFighterPositions[count];
        InstanceData instanceData;

        // XMMATRIX worldMatrix = XMMatrixScaling(0.00048f, 0.00048f, 0.00048f) * XMMatrixTranslation(positions[count].x, positions[count].y, positions[count].z);

        XMMATRIX worldMatrix = XMMatrixScaling(0.00048f, 0.00048f, 0.00048f) * XMMatrixTranslation(
                m_largeFighterPositions[count].x,
                m_largeFighterPositions[count].y,
                m_largeFighterPositions[count].z);


        XMStoreFloat4x4(&instanceData.world, XMMatrixTranspose(worldMatrix));

        XMVECTOR det;
        XMMATRIX invWorld = XMMatrixInverse(&det, worldMatrix);
        XMStoreFloat4x4(&instanceData.invWorld, XMMatrixTranspose(invWorld));

        m_largeInstances.push_back(instanceData);
    }

    m_largeFighters = new Unit();
    m_largeFighters->Initialize("..\\Assets\\Models\\Fighter.obj", _shaderPhong, &m_largeInstances);
    m_largeFighters->SetPosition({ 0.0f, 0.0f, 0.0f });
    m_largeFighters->SetScale({ 1.0f, 1.0f, 1.0f });
    _units.push_back(m_largeFighters);





    // Small fighters
    for (int count = 0; count < 100; count++)
    {
        SmallFighterData fighterData;

        fighterData.position =
        {
            RndF(-1.5f, 1.5f),
            RndF(-0.8f, 0.8f),
            RndF(-0.5f, 0.8f)
        };

        fighterData.targetIndex = rand() % 4;
        fighterData.destination = m_largeFighterPositions[fighterData.targetIndex];

        m_smallFighterData.push_back(fighterData);

        InstanceData instanceData;

        XMMATRIX worldMatrix = XMMatrixScaling(0.0001f, 0.0001f, 0.0001f) * XMMatrixTranslation(
                fighterData.position.x,
                fighterData.position.y,
                fighterData.position.z);

        XMStoreFloat4x4(&instanceData.world, XMMatrixTranspose(worldMatrix));

        XMVECTOR det;
        XMMATRIX invWorld = XMMatrixInverse(&det, worldMatrix);
        XMStoreFloat4x4(&instanceData.invWorld, XMMatrixTranspose(invWorld));

        m_smallInstances.push_back(instanceData);
    }

    m_smallFighters = new Unit();
    m_smallFighters->Initialize("..\\Assets\\Models\\Fighter.obj", _shaderPhong, &m_smallInstances);






}











void GameController::UpdateLargeFighters(float _deltaTime)
{
    const float speed = 0.8f;

    for (int count = 0; count < 4; count++)
    {
        XMFLOAT3 targetPosition = m_largeFighterOriginalPositions[count];

        if (count == m_selectedFighterIndex)
        {
            targetPosition = { 0.0f, 0.50f, -1.45f };
        }

        XMVECTOR position = XMLoadFloat3(&m_largeFighterPositions[count]);
        XMVECTOR destination = XMLoadFloat3(&targetPosition);

        XMVECTOR direction = destination - position;
        float distance = XMVectorGetX(XMVector3Length(direction));

        if (distance <= speed * _deltaTime)
        {
            m_largeFighterPositions[count] = targetPosition;
        }
        else
        {
            direction = XMVector3Normalize(direction);
            position += direction * speed * _deltaTime;

            XMStoreFloat3(&m_largeFighterPositions[count], position);
        }

        XMMATRIX worldMatrix = XMMatrixScaling(0.00048f, 0.00048f, 0.00048f) * XMMatrixTranslation(
                m_largeFighterPositions[count].x,
                m_largeFighterPositions[count].y,
                m_largeFighterPositions[count].z);

        XMStoreFloat4x4(&m_largeInstances[count].world, XMMatrixTranspose(worldMatrix));

        XMVECTOR det;
        XMMATRIX invWorld = XMMatrixInverse(&det, worldMatrix);

        XMStoreFloat4x4(&m_largeInstances[count].invWorld, XMMatrixTranspose(invWorld));
    }

    m_largeFighters->UpdateInstanceBuffer(m_largeInstances);
}






void GameController::UpdateSmallFighters(float _deltaTime)
{
    const float speed = 0.3f;

    for (size_t count = 0; count < m_smallFighterData.size(); count++)
    {
        SmallFighterData& fighterData = m_smallFighterData[count];

        XMVECTOR position = XMLoadFloat3(&fighterData.position);
        XMVECTOR destination = XMLoadFloat3(&fighterData.destination);

        XMVECTOR direction = destination - position;
        float distance = XMVectorGetX(XMVector3Length(direction));

        if (distance <= speed * _deltaTime)
        {
            fighterData.position = fighterData.destination;

            int targetIndex;

            do
            {
                targetIndex = rand() % 4;
            } while (targetIndex == fighterData.targetIndex);

            fighterData.targetIndex = targetIndex;
            fighterData.destination = m_largeFighterPositions[targetIndex];
        }
        else
        {
            direction = XMVector3Normalize(direction);
            position += direction * speed * _deltaTime;

            XMStoreFloat3(&fighterData.position, position);
        }

        XMMATRIX worldMatrix = XMMatrixScaling(0.0001f, 0.0001f, 0.0001f) * XMMatrixTranslation(
                fighterData.position.x,
                fighterData.position.y,
                fighterData.position.z);

        XMStoreFloat4x4(&m_smallInstances[count].world, XMMatrixTranspose(worldMatrix));

        XMVECTOR det;
        XMMATRIX invWorld = XMMatrixInverse(&det, worldMatrix);

        XMStoreFloat4x4(&m_smallInstances[count].invWorld, XMMatrixTranspose(invWorld));
    }

    m_smallFighters->UpdateInstanceBuffer(m_smallInstances);
}















void GameController::Run()
{
    m_toolsC->ShowForm();

    vector<IRenderable*> units;

    ShaderColor shaderColor = ShaderColor();
    shaderColor.Initialize();




    ShaderPhong shaderPhong = ShaderPhong();
    shaderPhong.Initialize();

    SobelProcessor sobelProcessor = SobelProcessor();
    sobelProcessor.Initialize();

    // SceneInitialize(units, &shaderColor, &shaderPhong, &shaderSobel);
    SceneInitialize(units, &shaderColor, &shaderPhong);






    m_renderer->GetBGColor()[0] = 0.0f;
    m_renderer->GetBGColor()[1] = 0.0f;
    m_renderer->GetBGColor()[2] = 0.0f;

    // Main message loop
    MSG msg = {};
    bool running = true;
    double previousTime = GetTime();

    while (running)
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (!running) break;
        double currentTime = GetTime();
        float deltaTime = static_cast<float>(currentTime - previousTime);
        previousTime = currentTime;

        UpdateLargeFighters(deltaTime);
        UpdateSmallFighters(deltaTime);

        shaderColor.ResetCurrentObjectIndex();
        shaderPhong.ResetCurrentObjectIndex();
        // shaderSobel.ResetCurrentObjectIndex();

        // m_renderer->Render(units, Camera::Current()->GetViewProjection());
        // m_renderer->Render(units, Camera::Current()->GetViewProjection(), &sobelProcessor, m_smallFighters);
        m_renderer->Render(units, Camera::Current()->GetViewProjection(), &sobelProcessor, m_toolsC->GetFightersData() ? m_smallFighters : nullptr);
    }

    for (auto u : units)
    {
        delete u;
    }
    units.clear();
    m_largeFighters = nullptr;
    delete m_smallFighters;
    m_smallFighters = nullptr;

    delete Camera::Current();
    Camera::SetCurrent(nullptr);
}

