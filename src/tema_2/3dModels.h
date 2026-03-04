#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"
#include <vector>
#include <string>

Mesh* CreateCube(const char* name, const glm::vec3& color);
Mesh* CreateBridge(const char* name, const glm::vec3& color);
Mesh* CreateTunnel(const char* name, const glm::vec3& color);
Mesh* CreateCylinder(const char* name, const glm::vec3& color);
Mesh* CreateSphere(const char* name, float radius, int div, const glm::vec3& color);