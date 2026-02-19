#ifndef FPCAMERA_H
#define FPCAMERA_H

// GLM Headers
#include <glm\glm.hpp>
#include <glm\gtc\matrix_transform.hpp>
#include <glm\gtc\type_ptr.hpp>

class FPCamera
{
public:
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 view;

    FPCamera();
    ~FPCamera();

    void Init(glm::vec3 position, glm::vec3 target, glm::vec3 up, glm::vec3 right);
    void Reset();
    void Update(double dt);
    float GetCameraX();
    float GetCameraZ(); 
    bool GetcCottage();
    void Refresh();
    glm::vec3 GetCameraPos();


    const static int SENSITIVITY = 15;
    double mouseX, mouseY;
    float cottageX = 345;
    float cottageZ = 45;
    bool cCottage;
    bool isDirty;   // indicate if there is a need to recalculate the camera attributes
};

#endif

