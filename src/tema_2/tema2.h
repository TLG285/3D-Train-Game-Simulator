#pragma once
#include "3dModels.h"
#include "components/simple_scene.h"
#include "lab_camera.h"
#include "components/text_renderer.h"
#define TERRAIN_PLAIN    0
#define TERRAIN_WATER    1
#define TERRAIN_MOUNTAIN 2
#define TERRAIN_STATION  3
#define MAP_SIZE 36

#include <vector>
#include <string>
namespace m1
{
    struct RailNode {
        glm::ivec2 gridPos;
        glm::vec3 worldPos;
        std::vector<RailNode*> neighbors;
        int type;
        RailNode(int x, int z, int t)
        {
            this->gridPos = glm::ivec2(x, z);
            this->type = t;
            this->worldPos = glm::vec3(x - 15 + 0.5f, 0, z - 15 + 0.5f);
        }
    };

    // Enum pentru tipul vagonului
    enum CarType { LOCOMOTIVE, WAGON };

    // Structura modificat? pentru lista de vagoane
    struct Train {
        RailNode* currentNode;
        RailNode* targetNode;
        float progress;
        CarType type;    // Locomotiva sau Vagon
        bool isReversed;
        int colorType;
    };

    class Tema2 : public gfxc::SimpleScene
    {
    public:
        Tema2();
        ~Tema2();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
        void RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix) override;
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;
        void RenderTrain(glm::vec3 position, float angle);
        void Tema2::RenderWagon(glm::vec3 position, float angle, int colorType);
        void Tema2::RenderSimpleTree(glm::vec3 position);
        void Tema2::RenderHUD();
        void Tema2::RenderGUIBox(float x, float y, float w, float h, int color);
        void Tema2::GenerateOrders();
        void Tema2::ReverseTrain();
        void Tema2::InitTrain(int startX, int startZ);
        void Tema2::RenderStation(glm::vec3 position, float rotation, int colorType);
        void Tema2::RenderMapBorder();
        void Tema2::RenderRedStation(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, const glm::vec3& color, float mixFactor);
        void AddWagon(int type);
        implemented::Camera* camera;
        glm::mat4 projectionMatrix;
        bool renderCameraTarget;

        //creez camera pentru minimap
        implemented::Camera* minimapCamera;
        glm::mat4 minimap_projection_matrix;

        // TODO(student): If you need any other class variables, define them here.
        float fov;
        float left, right, bottom, top;
        float zNear, zFar;
        bool isPerspective;
        Train myTrain;
        int mapGrid[MAP_SIZE][MAP_SIZE];
        RailNode* nodeGrid[MAP_SIZE][MAP_SIZE];
        std::vector<RailNode*> allNodes;
        std::vector<Train> trainCars;
        glm::vec3 smoothDirection;
        std::vector<glm::vec3> carSmoothDirs;
        float trainSpeed = 2.0f;
        bool isMoving = false;
        bool hasStarted = false;
        bool isThirdPersonCamera = true;
        glm::vec3 trainPosition;
        glm::vec3 trainDirection;
        gfxc::TextRenderer* textRenderer;
        float gameTime = 200.0f;
        bool isGameActive = false;
        bool isGameOver = false;
        int score = 0;
        float cooldown;
        std::vector<int> targetOrders;
        int currentOrderIndex = 0;
        bool isWaitingInStation = false;
        float stationWaitTimer = 0.0f;
        glm::vec3 color_main_station;
    };
}   // namespace m1
