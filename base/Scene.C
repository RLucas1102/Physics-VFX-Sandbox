#include "Scene.h"

using namespace lux;

// ------
// Scene
// ------

Scene::Scene()
    : _initialized(false), _frame(0)
{
}

std::shared_ptr<Scene> Scene::pScene = nullptr;

void Scene::init(const std::vector<std::string>& args)
{
    
    openvdb::initialize();
    
    // -------
    // Camera
    // -------

    std::cout << "Setting up camera. . ." << std::endl;
    
    float zdist = 15;
    this->setupCamera(zdist);
    
    std::cout << "Done!" << std::endl;
    
    // -------------------------------------------------------

    // --------
    // Volumes
    // --------

    VSP<float> sphere1 = sphere(1.0f);

    MeshSP cabinMesh = mesh();
    cabinMesh->loadObj("models/cabin/wallsAndPosts.obj");

    VGSP<openvdb::FloatGrid> cabinGrid = grid<openvdb::FloatGrid>();
    cabinGrid->initLevelSet(createLevelSet(cabinMesh, 0.01));

    VSP<float> griddedCabin = gridField<openvdb::FloatGrid, float>(cabinGrid);
    griddedCabin = -griddedCabin;

    VSP<openvdb::Vec3s> white = constant(openvdb::Vec3s(1.0f, 1.0f, 1.0f));
    VSP<openvdb::Vec3s> cabin_wood = constant(openvdb::Vec3s(0.463f, 0.341f, 0.227f));

    VSP<float> outputV = constant(-1000.0f);
    VSP<Color> outputC = constant(Color(0,0,0,0));

    outputV = Union(outputV, griddedCabin);
    outputV = Union(outputV, sphere1);
    outputC = outputC * mask(-griddedCabin) + toColor(cabin_wood) * mask(griddedCabin);
    outputC = outputC * mask(-sphere1) + toColor(white) * mask(sphere1);
    
    // -------------------------------------------------------
    
    // -------
    // Lights
    // -------

    // Create Deep Shadow Maps
    std::cout << "Creating Deep Shadow Maps. . ." << std::endl;
    
    float DSMGridDim     = 50;
    float DSMVxSize      = 0.01;
    float DSMDg          = 0.0;
    openvdb::CoordBBox DSMBBox = openvdb::CoordBBox(openvdb::Coord(-DSMGridDim, -DSMGridDim, -DSMGridDim),
                                                    openvdb::Coord( DSMGridDim,  DSMGridDim,  DSMGridDim));

    Light key = pointLight(Vector(0,1,0), Color(1, 1, 1, 0.0));
    key->setKappa(1.0);
    key->setDs(0.01);
    key->createDSM(mask(outputV), DSMBBox, DSMVxSize, DSMDg);
    
    std::cout << "Key light done!" << std::endl;

    // -------------------------------------------------------

    // Finalize scene
    _volumes.push_back(clamp(outputV * constant(300.0f), 0.0f, 5.0f));
    _materials.push_back(outputC);
    _lights.push_back(key);

    // Scene initialized
    _initialized = true;

}

void Scene::setupCamera(float zdist)
{
    std::shared_ptr<Camera> cam = std::make_shared<Camera>();
    
    Vector pos = Vector(0,0,zdist);
    Vector lookAt = Vector(0,0,0);
    Vector view = lookAt - pos;
    Vector axis = Vector(0,1,0);

    cam->setFov(60);
    cam->setLookAt(lookAt);
    cam->setRotAxis(axis);
    cam->setEyeViewUp( pos, view, Vector(0,1,0) );
    _cam = cam;
}

void Scene::update(int n_frames,
                   int current,
                   int start)
{
    float theta = 360/n_frames * M_PI / 180;
    if (current == start) {
        theta *= start;
    } 

    // Move camera in here for turntable
    Vector pos = _cam->eye();
    Vector axis = _cam->rotAxis();
    Vector lookAt = _cam->lookAt();

    Vector X = pos;
    float Cos = std::cos(theta);
    float ax = axis * X;
    Vector xa = X^axis;
    pos = X * Cos + axis * ax * (1 - Cos) + xa * std::sin(theta);

    Vector view = lookAt - pos;

    _cam->setEyeViewUp( pos, view, Vector(0,1,0) );

}

//-----------------------------------------------------------------------------

// -----------------
// Helper Functions
// -----------------

SC lux::CreateScene()
{
    return lux::Scene::Instance();
}

//-----------------------------------------------------------------------------