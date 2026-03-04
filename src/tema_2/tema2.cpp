#include "tema2.h"

#include <vector>
#include <string>
#include <iostream>
#include <ctime>
using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tema2::Tema2()
{
}


Tema2::~Tema2()
{
}


void Tema2::Init()
{
    renderCameraTarget = false;
    glm::ivec2 resolution = window->GetResolution();
    // setup camere
    camera = new implemented::Camera();
    camera->Set(glm::vec3(0, 2, 3.5f), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    minimapCamera = new implemented::Camera();
    minimapCamera->Set(glm::vec3(0, 10, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, -1));
    float mapSize = 10.0f;
    minimap_projection_matrix = glm::ortho(-mapSize, mapSize, -mapSize, mapSize, 0.1f, 50.0f);
    textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
    // incarca font-ul cu minecraft
    textRenderer->Load("assets/fonts/Minecraft.ttf", 72);
    smoothDirection = glm::vec3(0, 0, 1);
    // Harta
    const int layout[30][30] = {
         {2,2,2,2,2,2,0,0,0,0,0,0,0,0,2,2,10,4,4,4,4,4,4,4,4,4,4,0,0,0},
         {2,2,0,8,0,0,0,0,0,4,4,4,4,4,4,2,0,0,0,0,0,0,2,0,0,0,4,0,0,0},
         {2,2,0,4,0,0,1,1,1,5,1,1,1,1,5,2,2,2,2,2,2,2,2,0,0,0,4,0,0,0},
         {2,2,0,4,0,0,1,1,1,5,1,1,1,1,4,4,4,4,4,6,6,6,6,4,4,4,4,0,0,0},
         {2,2,0,4,0,0,0,1,1,5,1,1,1,1,0,0,0,0,0,2,2,2,2,2,2,0,4,0,0,0},
         {2,0,0,4,0,0,0,0,1,5,1,1,1,0,0,0,0,0,0,0,2,2,2,2,2,0,4,0,0,0},
         {0,0,0,4,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0},
         {0,0,0,4,0,0,0,0,0,0,0,3,0,0,2,2,2,2,2,2,0,0,0,3,0,0,4,0,0,0},
         {0,0,0,4,0,0,0,0,3,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,4,0,0,0},
         {0,1,1,5,1,1,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,4,0,0,0},
         {0,1,1,5,1,1,1,0,0,2,2,2,2,2,6,6,6,6,6,6,6,2,2,2,2,3,4,0,0,0},
         {0,1,1,5,1,1,1,0,3,2,2,2,2,2,6,2,2,2,2,2,6,2,2,2,2,0,4,0,0,0},
         {0,1,1,5,1,1,1,0,0,2,2,2,2,2,6,2,2,2,2,2,4,4,4,4,4,4,4,0,0,0},
         {0,1,1,5,1,1,0,0,3,0,2,2,2,2,6,2,2,2,2,2,4,0,0,0,0,0,4,0,0,0},
         {0,0,0,4,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,4,0,0,0,0,0,4,0,0,0},
         {0,0,0,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,0,0,0},
         {0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,1,1,1,1,0,0,0,2,0},
         {2,2,2,4,0,0,0,3,0,0,0,0,3,0,0,0,0,1,1,1,5,1,1,1,1,0,0,2,0,0},
         {2,2,2,6,2,0,0,0,0,0,3,0,0,0,3,0,0,1,1,1,5,1,1,1,1,0,0,0,0,0},
         {2,2,2,6,2,2,2,0,3,0,0,0,3,0,0,0,0,1,1,1,5,1,1,1,1,0,7,0,0,0},
         {2,2,2,6,2,2,2,2,0,0,0,0,0,0,0,0,3,0,1,1,5,1,1,1,1,0,4,0,0,0},
         {2,2,2,6,2,2,2,2,2,0,0,2,2,2,2,0,0,0,0,0,4,0,1,1,1,0,4,0,0,0},
         {0,0,0,4,4,4,4,4,4,4,4,4,2,2,2,2,2,2,0,0,4,0,1,1,1,0,4,0,0,0},
         {0,9,0,4,0,0,0,0,0,0,0,4,2,2,2,2,2,2,2,0,4,0,0,0,0,0,4,0,0,0},
         {0,4,0,4,0,3,0,0,0,0,0,4,4,4,4,6,6,6,6,4,4,4,4,6,6,6,6,2,0,0},
         {0,4,0,4,0,1,1,1,1,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,2,2,2,2,0,0},
         {0,4,0,4,0,1,1,1,1,1,0,3,0,0,0,0,2,2,2,2,0,3,0,2,2,2,2,2,2,0},
         {0,4,4,4,0,1,1,1,1,1,1,0,0,3,0,0,2,2,2,2,0,0,2,2,2,2,2,2,2,0},
         {0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,2,2,0,0,0,2,2,2,2,2,2,2,0},
         {0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,0}
    };

    for (int i = 0; i < 30; i++) {
        for (int j = 0; j < 30; j++)
        {
            mapGrid[i][j] = layout[i][j];
            nodeGrid[i][j] = nullptr;
            int t = mapGrid[i][j];
            if (t == 4 || t == 5 || t == 6 || t == 7 || t == 8 || t == 9 || t == 10) {
                RailNode* newNode = new RailNode(i, j, t);
                allNodes.push_back(newNode);
                nodeGrid[i][j] = newNode;
            }
        }
    }
    // Legare vecini
    int dirX[] = { 0, 0, 1, -1 };
    int dirZ[] = { 1, -1, 0, 0 };
    for (RailNode* node : allNodes) {
        for (int k = 0; k < 4; k++) {
            int ni = node->gridPos.x + dirX[k];
            int nj = node->gridPos.y + dirZ[k];
            if (ni >= 0 && ni < 30 && nj >= 0 && nj < 30 && nodeGrid[ni][nj] != nullptr) {
                node->neighbors.push_back(nodeGrid[ni][nj]);
            }
        }
    }
    isMoving = false;
    hasStarted = false;
    int numberOfCars = 1;
    int startX = 0;
    int startZ = 21;
    cooldown = 5.0;
    // Initializarea tren(locomotiva)
    InitTrain(startX, startZ);
    // Mesh-urile
    meshes["box_verde"] = CreateCube("box_verde", glm::vec3(0.2f, 0.7f, 0.2f));
    meshes["box_albastru"] = CreateCube("box_albastru", glm::vec3(0.1f, 0.4f, 0.9f));
    meshes["box_portocaliu"] = CreateCube("box_portocaliu", glm::vec3(1.0f, 0.5f, 0.0f));
    meshes["box_galben"] = CreateCube("box_galben", glm::vec3(1.0f, 0.9f, 0.1f));
    meshes["box_maro"] = CreateCube("box_maro", glm::vec3(0.5f, 0.3f, 0.1f));
    meshes["box_rosu"] = CreateCube("box_rosu", color_main_station);
    meshes["box_sina"] = CreateCube("box_sina", glm::vec3(0.3f, 0.3f, 0.3f));
    meshes["box_pod"] = CreateBridge("box_pod", glm::vec3(0.6f, 0.6f, 0.6f));
    meshes["box_tunel"] = CreateTunnel("box_tunel", glm::vec3(0.4f, 0.2f, 0.1f));
    meshes["train_body_green"] = CreateCube("train_body_green", glm::vec3(0.3f, 0.9f, 0.3f));
    meshes["train_body_yellow"] = CreateCube("train_body_yellow", glm::vec3(1.0f, 1.0f, 0.0f));
    meshes["train_body_orange"] = CreateCube("train_body_orange", glm::vec3(1.0f, 0.5f, 0.0f));
    meshes["train_body_blue"] = CreateCube("train_body_blue", glm::vec3(0.0f, 0.0f, 1.0f));
    meshes["train_base_yellow"] = CreateCube("train_base_yellow", glm::vec3(1.0f, 0.9f, 0.2f));
    meshes["train_boiler_blue"] = CreateCylinder("train_boiler_blue", glm::vec3(0.1f, 0.2f, 0.9f));
    meshes["train_wheel_red"] = CreateCylinder("train_wheel_red", glm::vec3(0.9f, 0.1f, 0.1f));
    meshes["train_chimney_pink"] = CreateCylinder("train_chimney_pink", glm::vec3(1.0f, 0.4f, 0.8f));
    meshes["sphere_verde"] = CreateSphere("sphere_verde", 1.0f, 30, glm::vec3(0.1f, 0.6f, 0.1f));
    meshes["box_trunchi_copac"] = CreateCube("box_trunchi_copac", glm::vec3(0.25f, 0.15f, 0.05f));
    meshes["sphere"] = CreateSphere("sphere", 0.5f, 30, glm::vec3(1.0f, 0.0f, 0.0f));
    meshes["box_maro_inchis"] = CreateCube("box_maro_inchis", glm::vec3(0.25f, 0.15f, 0.05f));
    // FOV
    fov = 60.0f;
    zNear = 0.01f;
    zFar = 200.0f;
    isPerspective = true;
    projectionMatrix = glm::perspective(glm::radians(fov), window->props.aspectRatio, zNear, zFar);

    {
        Shader* shader = new Shader("ShaderRedStation");
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src", "tema_2", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, "src", "tema_2", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }
}


void Tema2::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema2::Update(float deltaTimeSeconds)
{
    glm::ivec2 resolution = window->GetResolution();

    if (resolution.x == 0 || resolution.y == 0) {
        return;
    }
    if (isGameActive && !isGameOver) {
        gameTime -= deltaTimeSeconds;
        if (gameTime <= 0.0f) {
            gameTime = 0.0f;
            isGameOver = true;
            isGameActive = false;
            isMoving = false;
        }
    }

    // CAMERA (Third Person)
    if (isThirdPersonCamera && !trainCars.empty())
    {
        float distanceBehind = 2.5f;
        float heightOffset = 1.5f;
        float cameraRotationSpeed = 3.0f * deltaTimeSeconds;
        smoothDirection = (smoothDirection * (1.0f - cameraRotationSpeed)) + (trainDirection * cameraRotationSpeed);
        glm::vec3 cameraPos = trainPosition - (smoothDirection * distanceBehind) + glm::vec3(0, heightOffset, 0);
        glm::vec3 cameraTarget = trainPosition + (smoothDirection * 1.0f) + glm::vec3(0, 0.5f, 0);
        camera->Set(cameraPos, cameraTarget, glm::vec3(0, 1, 0));
    }

    glViewport(0, 0, resolution.x, resolution.y);
    projectionMatrix = glm::perspective(glm::radians(fov), window->props.aspectRatio, zNear, zFar);

    if (cooldown <= 0.0f && isWaitingInStation) {
        isWaitingInStation = false;
        cooldown = 5.0f;
        Train& head = trainCars[0];
        int t = head.currentNode->type;
        isMoving = true;
        gameTime += 30;
        if (t == 10 && targetOrders.size() == 0) {
            score += 300;
            cout << "MISSION COMPLETE! +300 Points" << endl;
            trainCars.resize(1);
            GenerateOrders();
        }
        else {
            AddWagon(t);
            bool found = false;
            for (int i = 0; i < targetOrders.size(); i++) {
                if (targetOrders[i] == t) {
                    score += 100;
                    found = true;
                    targetOrders.erase(targetOrders.begin() + i);
                    break;
                }
            }
            if (found == false) {
                score -= 200;
            }
        }
        ReverseTrain();
    }

    //daca asteapta in statie, vom scadea cooldown-ul
    if (!isMoving && isWaitingInStation)
        cooldown -= deltaTimeSeconds;

    if (window->KeyHold(GLFW_KEY_SPACE) && cooldown == 5.0f && !isWaitingInStation)
    {
        // prima pornire
        if (!hasStarted) {
            hasStarted = true;
            isGameActive = true;
            isGameOver = false;
            gameTime = 60.0f;
            score = 0;
            GenerateOrders();
            isMoving = true;
            cooldown = 5.0f;
        }
        // restart dupa GameOver
        else if (isGameOver) {
            hasStarted = true;
            isGameActive = true;
            isGameOver = false;
            gameTime = 60.0f;
            score = 0;
            cooldown = 5.0f;
            trainCars[0].type = LOCOMOTIVE;
            GenerateOrders();
            int startX = 0;
            int startZ = 21;
            InitTrain(startX, startZ);
            isMoving = true;
        }

        // daca nu se misca, inseamna ca suntem in gara
        else if (!isMoving && !trainCars.empty())
        {
            Train& head = trainCars[0];
            int t = head.currentNode->type;
            if (t == 7 || t == 8 || t == 9 || t == 10)
            {
                isWaitingInStation = true;
            }
        }
    }

    // Miscarea trenului
    if (trainCars.empty()) return;
    Train& leader = trainCars[0];
    if (isMoving && leader.targetNode != nullptr)
    {
        float moveStep = deltaTimeSeconds * trainSpeed;
        for (auto& car : trainCars) car.progress += moveStep;
        if (leader.progress >= 1.0f)
        {
            glm::ivec2 gridFwd = leader.targetNode->gridPos - leader.currentNode->gridPos;
            glm::ivec2 gridRight(-gridFwd.y, gridFwd.x);
            glm::ivec2 gridLeft(gridFwd.y, -gridFwd.x);
            RailNode* nextRoute = nullptr;
            RailNode* prevNode = leader.currentNode;
            RailNode* intersection = leader.targetNode;
            std::vector<RailNode*> validNeighbors;
            for (auto* n : intersection->neighbors) {
                if (n != prevNode) validNeighbors.push_back(n);
            }

            if (validNeighbors.empty()) {
                nextRoute = nullptr;
            }
            else if (validNeighbors.size() == 1) {
                nextRoute = validNeighbors[0];
            }
            else {
                for (auto* n : validNeighbors) {
                    glm::ivec2 dirToNeighbor = n->gridPos - intersection->gridPos;
                    if (window->KeyHold(GLFW_KEY_W) && dirToNeighbor == gridFwd)   nextRoute = n;
                    if (window->KeyHold(GLFW_KEY_D) && dirToNeighbor == gridRight) nextRoute = n;
                    if (window->KeyHold(GLFW_KEY_A) && dirToNeighbor == gridLeft)  nextRoute = n;
                }
            }
            // shiftare vagoanele
            for (int i = trainCars.size() - 1; i > 0; i--) {
                trainCars[i].currentNode = trainCars[i - 1].currentNode;
                trainCars[i].targetNode = trainCars[i - 1].targetNode;
                trainCars[i].progress = 0.0f;
            }
            leader.currentNode = leader.targetNode;
            leader.progress = 0.0f;

            if (nextRoute != nullptr) {
                leader.targetNode = nextRoute;
                isMoving = true;
            }
            else {
                leader.targetNode = nullptr;
                isMoving = false;
            }
        }
    }

    // restart din intersectie
    else if (hasStarted && !isMoving && leader.targetNode == nullptr)
    {
        int fx = 0, fz = 0;
        if (abs(trainDirection.x) > abs(trainDirection.z)) fx = (trainDirection.x > 0 ? 1 : -1);
        else fz = (trainDirection.z > 0 ? 1 : -1);

        glm::ivec2 gridFwd(fx, fz);
        glm::ivec2 gridRight(-gridFwd.y, gridFwd.x);
        glm::ivec2 gridLeft(gridFwd.y, -gridFwd.x);

        RailNode* chosen = nullptr;
        for (auto* n : leader.currentNode->neighbors) {
            glm::ivec2 dirToNeighbor = n->gridPos - leader.currentNode->gridPos;
            if (window->KeyHold(GLFW_KEY_W) && dirToNeighbor == gridFwd)   chosen = n;
            if (window->KeyHold(GLFW_KEY_D) && dirToNeighbor == gridRight) chosen = n;
            if (window->KeyHold(GLFW_KEY_A) && dirToNeighbor == gridLeft)  chosen = n;
        }

        if (chosen != nullptr) {
            leader.targetNode = chosen;
            isMoving = true;
            for (auto& car : trainCars) car.progress = 0.0f;
        }
    }

    // randarea cu protectie la disparitie

    if (glm::length(trainDirection) < 0.01f) {
        trainDirection = glm::vec3(0, 0, 1);
    }
    if (carSmoothDirs.size() != trainCars.size()) {
        carSmoothDirs.assign(trainCars.size(), trainDirection);
    }

    float rotSpeed = 15.0f * deltaTimeSeconds;

    for (int i = 0; i < trainCars.size(); i++)
    {
        Train& car = trainCars[i];
        glm::vec3 currentPos;
        glm::vec3 targetDir;
        if (car.targetNode == nullptr) {
            currentPos = car.currentNode->worldPos;
            if (i == 0) targetDir = trainDirection;
            else targetDir = carSmoothDirs[i];
        }
        else {
            currentPos = glm::mix(car.currentNode->worldPos, car.targetNode->worldPos, car.progress);
            glm::vec3 diff = car.targetNode->worldPos - car.currentNode->worldPos;
            if (glm::length(diff) > 0.01f) {
                targetDir = glm::normalize(diff);
            }
            else {
                targetDir = glm::vec3(0, 0, 1);
            }
        }
        if (car.isReversed) targetDir = -targetDir;
        // CALCUL ROTAȚIE
        glm::vec3 smoothDir = carSmoothDirs[i];
        if (glm::length(smoothDir) < 0.01f) smoothDir = targetDir;
        smoothDir = (smoothDir * (1.0f - rotSpeed)) + (targetDir * rotSpeed);
        if (glm::length(smoothDir) > 0.01f) {
            smoothDir = glm::normalize(smoothDir);
        }
        else {
            smoothDir = glm::vec3(0, 0, 1);
        }
        carSmoothDirs[i] = smoothDir;
        float angle = atan2(smoothDir.x, smoothDir.z) - 3.14f / 2;
        if (car.type == LOCOMOTIVE) {
            RenderTrain(currentPos, angle);
            trainPosition = currentPos;
            trainDirection = smoothDir;
        }
        else {
            RenderWagon(currentPos, angle, car.colorType);
        }
    }

    for (int x = 0; x < 30; x++)
    {
        for (int z = 0; z < 30; z++)
        {
            int terrainType = mapGrid[x][z];
            glm::mat4 modelMatrix = glm::mat4(1);
            glm::vec3 position = glm::vec3(x - 15, -1, z - 15);
            modelMatrix = glm::translate(modelMatrix, position);
            glm::mat4 sinaMat;
            glm::mat4 stationMat;
            glm::vec3 pos;
            switch (terrainType)
            {
            case 0: // campie
                RenderMesh(meshes["box_verde"], shaders["VertexColor"], modelMatrix);
                break;
            case 1: // apa
                modelMatrix = glm::translate(modelMatrix, glm::vec3(0, -0.2f, 0));
                RenderMesh(meshes["box_albastru"], shaders["VertexColor"], modelMatrix);
                break;
            case 2: // munte
                modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 3.0f, 1));
                RenderMesh(meshes["box_maro"], shaders["VertexColor"], modelMatrix);
                break;
            case 3: // gara
            {
                RenderMesh(meshes["box_verde"], shaders["VertexColor"], modelMatrix);
                RenderSimpleTree(position + glm::vec3(0, 1.0f, 0));
                break;
            }
            case 4: // sina normala
                glm::mat4 sinaMat = modelMatrix;
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 5: // pod peste apa
                RenderMesh(meshes["box_pod"], shaders["VertexColor"], modelMatrix);
                break;
            case 6: // tunel
                RenderMesh(meshes["box_tunel"], shaders["VertexColor"], modelMatrix);
                glm::mat4 modelTavanTunel = modelMatrix;
                modelTavanTunel = glm::translate(modelTavanTunel, glm::vec3(0.0f, 3.0f, 0.0f));
                RenderMesh(meshes["box_maro"], shaders["VertexColor"], modelTavanTunel);
                break;
            case 7: // GARA PORTOCALIE
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 7);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 8: // GARA GALBENA
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 8);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 9: // GARA ALBASTRA
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 9);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 10: // GARA ROSIE
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(-1.0f, 0.0f, 0.0f), 0.0f, 10);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            }
        }
    }
    RenderMapBorder();
    // MINIMAPA
    int mapX = 0;
    int mapY = 0;
    int mapW = resolution.x / 4;
    int mapH = resolution.y / 4;
    glViewport(mapX, mapY, mapW, mapH);
    glEnable(GL_SCISSOR_TEST);
    glScissor(mapX, mapY, mapW, mapH);
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0, 0, 0, 1);
    // pozitionare camera minimap
    glm::vec3 centerPos = glm::vec3(trainPosition.x, 0, trainPosition.z);
    minimapCamera->Set(centerPos + glm::vec3(0, 20, 0), centerPos, glm::vec3(0, 0, -1));
    auto* cameraPrincipala = this->camera;
    glm::mat4 proiectiePrincipala = this->projectionMatrix;
    this->camera = minimapCamera;
    this->projectionMatrix = minimap_projection_matrix;

    // harta pe minimap
    for (int x = 0; x < 30; x++)
    {
        for (int z = 0; z < 30; z++)
        {
            int terrainType = mapGrid[x][z];
            glm::mat4 modelMatrix = glm::mat4(1);
            glm::vec3 position = glm::vec3(x - 15, -1, z - 15);
            modelMatrix = glm::translate(modelMatrix, position);
            glm::mat4 sinaMat;
            glm::mat4 stationMat;
            glm::vec3 pos;
            switch (terrainType)
            {
            case 0: // campie
                RenderMesh(meshes["box_verde"], shaders["VertexColor"], modelMatrix);
                break;
            case 1: // apa
                modelMatrix = glm::translate(modelMatrix, glm::vec3(0, -0.2f, 0));
                RenderMesh(meshes["box_albastru"], shaders["VertexColor"], modelMatrix);
                break;
            case 2: // munte
                modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 3.0f, 1));
                RenderMesh(meshes["box_maro"], shaders["VertexColor"], modelMatrix);
                break;
            case 3: // copacii
            {
                RenderMesh(meshes["box_verde"], shaders["VertexColor"], modelMatrix);
                RenderSimpleTree(position + glm::vec3(0, 1.0f, 0));
                break;
            }

            case 4: // sina normala
                glm::mat4 sinaMat = modelMatrix;
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 5: //pod peste apa
                RenderMesh(meshes["box_pod"], shaders["VertexColor"], modelMatrix);
                break;
            case 6: //tunel
                RenderMesh(meshes["box_tunel"], shaders["VertexColor"], modelMatrix);
                glm::mat4 modelTavanTunel = modelMatrix;
                modelTavanTunel = glm::translate(modelTavanTunel, glm::vec3(0.0f, 3.0f, 0.0f));
                RenderMesh(meshes["box_maro"], shaders["VertexColor"], modelTavanTunel);
                break;
            case 7: // GARA PORTOCALIE
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 7);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 8: // GARA GALBENA
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 8);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 9: // GARA ALBASTRA
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 9);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            case 10: // GARA ROSIE
                stationMat = glm::mat4(1);
                pos = glm::vec3(x - 15, -0.5f, z - 15);
                stationMat = glm::translate(stationMat, pos);
                RenderStation(pos + glm::vec3(-1.0f, 0.0f, 0.0f), 0.0f, 10);
                sinaMat = glm::mat4(1);
                sinaMat = glm::translate(sinaMat, glm::vec3(x - 15, -1, z - 15));
                RenderMesh(meshes["box_sina"], shaders["VertexColor"], sinaMat);
                break;
            }
        }
    }
    RenderMapBorder();

    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, centerPos);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.5f));
        RenderMesh(meshes["sphere"], shaders["VertexColor"], modelMatrix);
    }
    this->camera = cameraPrincipala;
    this->projectionMatrix = proiectiePrincipala;
    glViewport(0, 0, resolution.x, resolution.y);
    RenderHUD();
}


void Tema2::FrameEnd()
{
    DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
}


void Tema2::RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    mesh->Render();
}


void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float cameraSpeed = 2.0f;

        if (!isThirdPersonCamera && window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
            if (window->KeyHold(GLFW_KEY_W)) {
                camera->MoveForward(cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_A)) {
                camera->TranslateRight(-cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_S)) {
                camera->MoveForward(-cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_D)) {
                camera->TranslateRight(cameraSpeed * deltaTime);
            }

            if (window->KeyHold(GLFW_KEY_Q)) {
                camera->TranslateUpward(-cameraSpeed * deltaTime);
            }
        }

        if (window->KeyHold(GLFW_KEY_E)) {
            camera->TranslateUpward(cameraSpeed * deltaTime);
        }
        if (window->KeyHold(GLFW_KEY_1)) {
            fov += deltaTime * 20;
        }
        if (window->KeyHold(GLFW_KEY_2)) {
            fov -= deltaTime * 20;
        }
        if (window->KeyHold(GLFW_KEY_R)) {
            left -= deltaTime * 20;
            right += deltaTime * 20;
        }
        if (window->KeyHold(GLFW_KEY_F)) {
            left += deltaTime * 20;
            right -= deltaTime * 20;
        }
        if (window->KeyHold(GLFW_KEY_T)) {
            bottom += deltaTime * 20;
            top -= deltaTime * 20;
        }
        if (window->KeyHold(GLFW_KEY_G)) {
            bottom -= deltaTime * 20;
            top += deltaTime * 20;
        }
    }

}


void Tema2::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_C) {
        isThirdPersonCamera = !isThirdPersonCamera;
    }
}


void Tema2::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event

    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {

            camera->RotateFirstPerson_OX(-sensivityOY * deltaY);
            camera->RotateFirstPerson_OY(-sensivityOX * deltaX);

        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            camera->RotateThirdPerson_OX(-sensivityOY * deltaY);
            camera->RotateThirdPerson_OY(-sensivityOX * deltaX);

        }
    }
}


void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}

void Tema2::RenderTrain(glm::vec3 position, float angle)
{
    float wheelDiam = 0.125f;
    float wheelRadius = wheelDiam / 2.0f;
    float wheelWidth = 0.05f;
    float chassisHeight = 0.025f;
    float chassisLength = 1.0f;
    float chassisWidth = chassisLength / 3;
    float cabinLength = 0.375f;
    float cabinHeight = 0.35f;
    float boilerLength = 0.5625f;
    float boilerHeight = 0.175f;
    float boilerRadius = boilerHeight / 2.0f;
    float noseLength = 0.0625f;
    float noseDiameter = boilerHeight / 5;
    float yGround = 0.0f;
    float yChassis = yGround + wheelDiam;
    float yBody = yChassis + chassisHeight;
    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, position);
    trainMatrix = glm::rotate(trainMatrix, angle, glm::vec3(0, 1, 0));
    trainMatrix = glm::translate(trainMatrix, glm::vec3(-0.5f, 0, 0));

    //  rotile
    float startWheelX = 0.125f;
    float distBetweenWheels = 0.125f;

    for (int i = 0; i < 7; i++)
    {
        float xPos = startWheelX + (i * distBetweenWheels);
        // Roti Stanga
        {
            glm::mat4 modelMatrix = trainMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xPos, wheelRadius, chassisWidth / 4.0f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelDiam, wheelWidth, wheelDiam));
            RenderMesh(meshes["train_wheel_red"], shaders["VertexColor"], modelMatrix);
        }
        // Roti Dreapta
        {
            glm::mat4 modelMatrix = trainMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xPos, wheelRadius, -chassisWidth / 4.0f - wheelWidth));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelDiam, wheelWidth, wheelDiam));
            RenderMesh(meshes["train_wheel_red"], shaders["VertexColor"], modelMatrix);
        }
    }

    // SASIUL
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, yChassis, -chassisWidth / 2.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(chassisLength, chassisHeight, chassisWidth));
        RenderMesh(meshes["train_base_yellow"], shaders["VertexColor"], modelMatrix);
    }

    // CABINA
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, yBody, -chassisWidth / 2.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(cabinLength, cabinHeight, chassisWidth));
        RenderMesh(meshes["train_body_green"], shaders["VertexColor"], modelMatrix);
    }

    // CAZANUL
    {
        glm::mat4 modelMatrix = trainMatrix;
        float xStart = cabinLength;
        float yCenter = yBody + boilerRadius;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(xStart, yCenter, 0));
        modelMatrix = glm::rotate(modelMatrix, RADIANS(-90.0f), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(boilerHeight, boilerLength, boilerHeight));
        RenderMesh(meshes["train_boiler_blue"], shaders["VertexColor"], modelMatrix);
    }

    // NASUL
    {
        glm::mat4 modelMatrix = trainMatrix;
        float xStart = cabinLength + boilerLength;
        float yCenter = yBody + boilerRadius;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(xStart, yCenter, 0));
        modelMatrix = glm::rotate(modelMatrix, RADIANS(-90.0f), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(noseDiameter, noseLength, noseDiameter));
        RenderMesh(meshes["train_chimney_pink"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema2::RenderWagon(glm::vec3 position, float angle, int colorType)
{
    float wheelDiam = 0.125f;
    float wheelRadius = wheelDiam / 2.0f;
    float wheelWidth = 0.05f;
    float wagonLength = 1.0f;
    float wagonWidth = wagonLength / 3.0f;
    float chassisHeight = 0.025f;
    float bodyHeight = 0.35f;
    float yGround = 0.0f;
    float yChassis = yGround + wheelDiam;
    float yBody = yChassis + chassisHeight;
    glm::mat4 wagonMatrix = glm::mat4(1);
    wagonMatrix = glm::translate(wagonMatrix, position);
    wagonMatrix = glm::rotate(wagonMatrix, angle, glm::vec3(0, 1, 0));
    wagonMatrix = glm::translate(wagonMatrix, glm::vec3(-0.5f, 0, 0));

    // rotile:
    float wheelPositionsX[] = { 0.2f, 0.8f };

    for (int i = 0; i < 2; i++)
    {
        float xPos = wheelPositionsX[i];

        // stanga
        {
            glm::mat4 modelMatrix = wagonMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xPos, wheelRadius, wagonWidth / 4.0f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelDiam, wheelWidth, wheelDiam));
            RenderMesh(meshes["train_wheel_red"], shaders["VertexColor"], modelMatrix);
        }
        // dreapta
        {
            glm::mat4 modelMatrix = wagonMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xPos, wheelRadius, -wagonWidth / 4.0f - wheelWidth));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(wheelDiam, wheelWidth, wheelDiam));
            RenderMesh(meshes["train_wheel_red"], shaders["VertexColor"], modelMatrix);
        }
    }

    // sasiu
    {
        glm::mat4 modelMatrix = wagonMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, yChassis, -wagonWidth / 2.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(wagonLength, chassisHeight, wagonWidth));
        RenderMesh(meshes["train_base_yellow"], shaders["VertexColor"], modelMatrix);
    }

    // cabina vatman
    {
        glm::vec3 bodyColor;
        glm::mat4 modelMatrix = wagonMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, yBody, -wagonWidth / 2.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(wagonLength, bodyHeight, wagonWidth));
        if (colorType == 7) RenderMesh(meshes["train_body_orange"], shaders["VertexColor"], modelMatrix);
        else if (colorType == 8) RenderMesh(meshes["train_body_yellow"], shaders["VertexColor"], modelMatrix);
        else if (colorType == 9) RenderMesh(meshes["train_body_blue"], shaders["VertexColor"], modelMatrix);
        else RenderMesh(meshes["train_body_green"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema2::RenderStation(glm::vec3 position, float rotation, int colorType)
{
    Mesh* coloredMesh = nullptr;
    if (colorType == 7) coloredMesh = meshes["box_portocaliu"];
    else if (colorType == 8) coloredMesh = meshes["box_galben"];
    else if (colorType == 9) coloredMesh = meshes["box_albastru"];
    else if (colorType == 10) coloredMesh = meshes["box_rosu"];
    else coloredMesh = meshes["box_verde"];
    Mesh* pillarMesh = meshes["box_maro_inchis"];
    float length = 4.0f;
    float platH = 0.6f;
    float h = 2.5f;
    float pThick = 0.2f;
    glm::mat4 baseMatrix = glm::mat4(1);
    baseMatrix = glm::translate(baseMatrix, position);
    baseMatrix = glm::rotate(baseMatrix, glm::radians(rotation), glm::vec3(0, 1, 0));
    glm::mat4 modelMatrix;
    {
        modelMatrix = baseMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, platH, length));
        if (colorType == 10) {
            RenderRedStation(coloredMesh, shaders["ShaderRedStation"], modelMatrix, glm::vec3(1.0f, 0.0f, 0.0f), gameTime);
        }
        else {
            RenderMesh(coloredMesh, shaders["VertexColor"], modelMatrix);

        }
    }
    {
        modelMatrix = baseMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(2.0f, 0.0f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, platH, length));
        if (colorType == 10) {
            RenderRedStation(coloredMesh, shaders["ShaderRedStation"], modelMatrix, glm::vec3(1.0f, 0.0f, 0.0f), gameTime);
        }
        else {
            RenderMesh(coloredMesh, shaders["VertexColor"], modelMatrix);

        }
    }
    glm::vec3 pillarPositions[] = {
        glm::vec3(0, 0, 0),
        glm::vec3(2.8f, 0, 0),
        glm::vec3(0, 0, length - pThick),
        glm::vec3(2.8f, 0, length - pThick)
    };

    for (int i = 0; i < 4; i++)
    {
        modelMatrix = baseMatrix;
        modelMatrix = glm::translate(modelMatrix, pillarPositions[i]);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(pThick, h, pThick));
        RenderMesh(pillarMesh, shaders["VertexColor"], modelMatrix);
    }
    {
        modelMatrix = baseMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(-0.2f, h, -0.2f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(3.4f, 0.15f, length + 0.4f));
        if (colorType == 10) {
            RenderRedStation(coloredMesh, shaders["ShaderRedStation"], modelMatrix, glm::vec3(1.0f, 0.0f, 0.0f), gameTime);
        }
        else {
            RenderMesh(coloredMesh, shaders["VertexColor"], modelMatrix);

        }
    }
}

void Tema2::RenderSimpleTree(glm::vec3 position)
{
    float treeHeight = 2.5f;
    float trunkThick = 0.3f;
    // TRUNCHIUL (Box Maro)
    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position);
        modelMatrix = glm::scale(modelMatrix, glm::vec3(trunkThick, treeHeight, trunkThick));
        RenderMesh(meshes["box_trunchi_copac"], shaders["VertexColor"], modelMatrix);
    }

    // COROANA (Sfera Verde)
    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, position + glm::vec3(0, treeHeight, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f));
        RenderMesh(meshes["sphere_verde"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema2::RenderGUIBox(float x, float y, float w, float h, int color)
{
    glm::ivec2 resolution = window->GetResolution();
    Mesh* meshToRender;
    switch (color)
    {
    case 7:
        meshToRender = meshes["box_portocaliu"];
        break;
    case 8:
        meshToRender = meshes["box_galben"];
        break;
    case 9:
        meshToRender = meshes["box_albastru"];
        break;
    default:
        // Pentru pachetele deja livrate sau tip necunoscut, nu afisam nimic
        return;
        break;
    }

    auto shader = shaders["VertexColor"];
    if (!shader || !shader->program) return;
    shader->Use();
    glm::mat4 projection = glm::ortho(0.0f, (float)resolution.x, (float)resolution.y, 0.0f, -10.0f, 10.0f);
    glm::mat4 view = glm::mat4(1);
    glm::mat4 model = glm::mat4(1);
    model = glm::translate(model, glm::vec3(x, y, 0));
    model = glm::scale(model, glm::vec3(w, h, 1));
    model = glm::translate(model, glm::vec3(0.5f, 0.5f, 0));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "View"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shader->program, "Model"), 1, GL_FALSE, glm::value_ptr(model));
    glDisable(GL_DEPTH_TEST);
    meshToRender->Render();
    glEnable(GL_DEPTH_TEST);
}

void Tema2::RenderHUD()
{
    glm::ivec2 resolution = window->GetResolution();
    textRenderer->UpdateProjection(resolution.x, resolution.y);
    float globalScale = resolution.x / 1280.0f;
    float fontBaseScale = 0.5f * globalScale;
    float charWidth = 45.0f;
    {
        std::string timeStr = "Time: " + std::to_string((int)gameTime);
        float strWidth = timeStr.length() * charWidth * fontBaseScale;
        float textX = (resolution.x - strWidth) / 2.0f;
        float textY = 60.0f * globalScale;
        glm::vec3 timerColor = (gameTime <= 10.0f) ? glm::vec3(1, 0, 0) : glm::vec3(1, 1, 1);
        textRenderer->RenderText(timeStr, textX, textY, fontBaseScale, timerColor);
    }
    // SCOR
    {
        std::string scoreStr = "Score: " + std::to_string(score);
        float strWidth = scoreStr.length() * charWidth * fontBaseScale;
        float textX = (resolution.x - strWidth) / 2.0f;
        float textY = 120.0f * globalScale;
        textRenderer->RenderText(scoreStr, textX, textY, fontBaseScale, glm::vec3(1, 1, 0));
    }

    // COMENZILE 
    if (isGameActive && !isGameOver)
    {
        float boxSize = 60.0f * globalScale;
        float gap = 20.0f * globalScale;
        float startX = resolution.x - (3 * boxSize) - (3 * gap) - (50.0f * globalScale);
        float startY = resolution.y - boxSize - (50.0f * globalScale);
        if (targetOrders.size() == 0) {
            std::string text1 = "GO TO THE CENTRAL";
            std::string text2 = "STATION";
            float textScale = fontBaseScale * 0.8f;
            float charW = 45.0f;
            float w1 = text1.length() * charW * textScale;
            float w2 = text2.length() * charW * textScale;
            float x1 = resolution.x - w1 - (50.0f * globalScale);
            float x2 = resolution.x - w2 - (50.0f * globalScale);
            float yPos = resolution.y - (150.0f * globalScale);
            textRenderer->RenderText(text1, x1, yPos, textScale, glm::vec3(1, 1, 0));
            textRenderer->RenderText(text2, x2, yPos + (50.0f * globalScale), textScale, glm::vec3(1, 1, 0));

        }
        else {
            textRenderer->RenderText("Orders:", startX, startY - (40.0f * globalScale), fontBaseScale * 0.8f, glm::vec3(1, 1, 1));
            for (int i = 0; i < targetOrders.size(); i++)
            {
                float xPos = startX + i * (boxSize + gap);
                int drawType = (i < currentOrderIndex) ? 0 : targetOrders[i];
                RenderGUIBox(xPos, startY, boxSize, boxSize, drawType);
            }
        }
    }
    if (isWaitingInStation) {

        std::string waitStr = "PROCESSING CARGO... " + std::to_string((int)cooldown);
        float strWidth = waitStr.length() * charWidth * fontBaseScale;
        float textX = (resolution.x - strWidth) / 2.0f;
        textRenderer->RenderText(waitStr, textX, resolution.y - (200.0f * globalScale), fontBaseScale, glm::vec3(0, 1, 0));
    }
    if (!hasStarted && !isGameActive) {
        std::string startMsg = "PRESS SPACE TO START";
        float currentScale = fontBaseScale * 1.2f;
        float strWidth = startMsg.length() * charWidth * currentScale;
        float textX = (resolution.x - strWidth) / 2.0f;

        textRenderer->RenderText(startMsg, textX, resolution.y / 2.0f, currentScale, glm::vec3(1, 1, 1));
    }
    // GAME OVER
    if (isGameOver)
    {
        std::string overStr = "GAME OVER";
        float scale1 = fontBaseScale * 1.5f;
        float w1 = overStr.length() * charWidth * scale1;
        textRenderer->RenderText(overStr, (resolution.x - w1) / 2.0f, resolution.y / 2.0f - (100.0f * globalScale), scale1, glm::vec3(1, 0, 0));

        std::string finalScore = "Final Score: " + std::to_string(score);
        float scale2 = fontBaseScale;
        float w2 = finalScore.length() * charWidth * scale2;
        textRenderer->RenderText(finalScore, (resolution.x - w2) / 2.0f, resolution.y / 2.0f + (20.0f * globalScale), scale2, glm::vec3(1, 1, 1));

        std::string restartMsg = "Press SPACE to Restart";
        float scale3 = fontBaseScale * 0.8f;
        float w3 = restartMsg.length() * charWidth * scale3;
        textRenderer->RenderText(restartMsg, (resolution.x - w3) / 2.0f, resolution.y / 2.0f + (80.0f * globalScale), scale3, glm::vec3(0.8f, 0.8f, 0.8f));
    }
}

//generam comenzile random
void Tema2::GenerateOrders()
{
    targetOrders.clear();
    for (int i = 0; i < 3; i++) {
        int r = rand() % 3;
        int stationID = 0;
        if (r == 0) {
            stationID = 7;
        }
        else if (r == 1) {
            stationID = 8;
        }
        else {
            stationID = 9;
        }
        targetOrders.push_back(stationID);
    }
    std::cout << std::endl;
    currentOrderIndex = 0;
}

void Tema2::ReverseTrain()
{
    int n = trainCars.size();
    if (n == 0) return;
    for (int i = 0; i < n; i++) {
        if (trainCars[i].targetNode == nullptr) {
            trainCars[i].progress = 0.0f;
        }
        else {
            RailNode* temp = trainCars[i].currentNode;
            trainCars[i].currentNode = trainCars[i].targetNode;
            trainCars[i].targetNode = temp;
            trainCars[i].progress = 1.0f - trainCars[i].progress;
        }
    }
    // Daca avem mai mult de 2 piese (Locomotiva + Vagon Vechi + Vagon Nou)
    if (n > 2) {
        int ultimulVechi = n - 2; // Indexul vagonului dinaintea celui nou
        Train tempObj = trainCars[0];
        trainCars[0] = trainCars[ultimulVechi];
        trainCars[ultimulVechi] = tempObj;
        // Inversam vagoanele de la mijloc (daca exista)
        int stanga = 1;
        int dreapta = ultimulVechi - 1;
        while (stanga < dreapta) {
            Train aux = trainCars[stanga];
            trainCars[stanga] = trainCars[dreapta];
            trainCars[dreapta] = aux;
            stanga++;
            dreapta--;
        }
        // Copiem culoarea de la noul cap la fosta locomotiva
        trainCars[ultimulVechi].colorType = trainCars[0].colorType;
        // Setam cine e locomotiva si cine e vagon
        trainCars[0].type = LOCOMOTIVE;
        trainCars[ultimulVechi].type = WAGON;
    }
    else {
        trainCars[0].type = LOCOMOTIVE;
    }
    // Ne asiguram ca toate celelalte sunt vagoane
    for (int i = 1; i < n; i++) {
        trainCars[i].type = WAGON;
    }
    Train& cap = trainCars[0];
    if (cap.targetNode == nullptr)
    {
        glm::vec3 directieSpate = -trainDirection;
        RailNode* vecinBun = nullptr;
        float celMaiBunDot = -2.0f;
        for (int i = 0; i < cap.currentNode->neighbors.size(); i++) {
            RailNode* vecin = cap.currentNode->neighbors[i];
            glm::vec3 directieVecin = glm::normalize(vecin->worldPos - cap.currentNode->worldPos);
            float dot = glm::dot(directieVecin, directieSpate);
            if (dot > celMaiBunDot) {
                celMaiBunDot = dot;
                vecinBun = vecin;
            }
        }
        if (vecinBun != nullptr) {
            cap.targetNode = vecinBun;
        }
        else if (cap.currentNode->neighbors.size() > 0) {
            cap.targetNode = cap.currentNode->neighbors[0];
        }
    }
    if (cap.targetNode != nullptr) {
        glm::vec3 diff = cap.targetNode->worldPos - cap.currentNode->worldPos;
        if (glm::length(diff) > 0.01f) {
            trainDirection = glm::normalize(diff);
            smoothDirection = trainDirection;
            carSmoothDirs.clear();
            for (int i = 0; i < n; i++) {
                carSmoothDirs.push_back(trainDirection);
            }
        }
    }
}

// initializam trenul la pozitia data
void Tema2::InitTrain(int startX, int startZ)
{
    trainCars.clear();
    Train car;
    car.type = LOCOMOTIVE;
    car.progress = 0.0f;
    car.isReversed = false;
    car.currentNode = nodeGrid[startX][startZ];
    int nextZ = startZ + 1;
    if (nextZ < 30 && nodeGrid[startX][nextZ] != nullptr) {
        car.targetNode = nodeGrid[startX][nextZ];
    }
    else {
        car.targetNode = car.currentNode;
    }
    trainCars.push_back(car);

    if (!trainCars.empty()) {
        trainPosition = trainCars[0].currentNode->worldPos;
        if (trainCars[0].targetNode)
            trainDirection = glm::normalize(trainCars[0].targetNode->worldPos - trainCars[0].currentNode->worldPos);
    }
}

// adauga la trenul curent un vagon de culoarea specificata
void Tema2::AddWagon(int type)
{
    if (trainCars.empty()) return;
    Train newWagon;
    newWagon.type = WAGON;
    newWagon.progress = 0.0f;
    newWagon.isReversed = false;
    newWagon.colorType = type;
    Train& lastCar = trainCars.back();
    newWagon.currentNode = lastCar.currentNode;
    newWagon.targetNode = lastCar.currentNode;
    trainCars.push_back(newWagon);
}

void Tema2::RenderMapBorder()
{
    // 2 = Munte, 0 = Pamant, -1 = GAURA
    static const int decorLayout[36][36] = {
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}
    };
    for (int i = 0; i < 36; i++) {
        for (int j = 0; j < 36; j++) {
            int tip = decorLayout[i][j];
            if (tip == -1) continue;
            glm::mat4 modelMatrix = glm::mat4(1);
            glm::vec3 position = glm::vec3(i - 18, -1, j - 18);
            modelMatrix = glm::translate(modelMatrix, position);
            if (tip == 2) {
                modelMatrix = glm::scale(modelMatrix, glm::vec3(1, 3.0f, 1));
                RenderMesh(meshes["box_maro"], shaders["VertexColor"], modelMatrix);
            }
            else if (tip == 0) {
                RenderMesh(meshes["box_verde"], shaders["VertexColor"], modelMatrix);
                if ((i + j) % 7 == 0) {
                    RenderSimpleTree(position + glm::vec3(0, 1.0f, 0));
                }
            }
        }
    }
}

void Tema2::RenderRedStation(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color, float receivedGameTime)
{
    if (!mesh || !shader || !shader->GetProgramID())
        return;
    glUseProgram(shader->program);
    int model_mat_location = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(model_mat_location, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    int view_mat_location = glGetUniformLocation(shader->program, "View");
    glUniformMatrix4fv(view_mat_location, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    int projection_mat_location = glGetUniformLocation(shader->program, "Projection");
    glUniformMatrix4fv(projection_mat_location, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    int location_time = glGetUniformLocation(shader->program, "u_GameTime");
    glUniform1f(location_time, receivedGameTime);
    int location_color = glGetUniformLocation(shader->program, "u_TargetColor");
    if (location_color != -1) {
        glUniform3fv(location_color, 1, glm::value_ptr(color));
    }
    glBindVertexArray(mesh->GetBuffers()->m_VAO);
    glDrawElements(mesh->GetDrawMode(), static_cast<int>(mesh->indices.size()), GL_UNSIGNED_INT, 0);
}