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

    // ------
    // Noise
    // ------

    std::cout << "Creating noise grid. . ." << std::endl;

    unsigned int seed = 2016;
    float noiseGridDim     = 256;
    float noiseVxSize      = 0.01;
    openvdb::CoordBBox noiseBBox = openvdb::CoordBBox(openvdb::Coord(-noiseGridDim, -noiseGridDim, -noiseGridDim),
                                                      openvdb::Coord( noiseGridDim,  noiseGridDim,  noiseGridDim));
    Noise<openvdb::Vec3s> noiseGrid = std::make_shared<ValueNoise<openvdb::Vec3s>>(seed, noiseBBox, noiseVxSize);
    
    std::cout << "Done!" << std::endl;
    
    // -------------------------------------------------------

    // -----
    // Cave
    // -----
    std::cout << "Creating cave. . ." << std::endl;

    float r5 = 0.7;
    float g5 = 0.7;
    float f5 = 3.0;
    float l5 = 2.0;
    openvdb::Vec3s xt5(0,0,0);
    int ly5 = 7;

    NoiseParams N5 = noiseParams(r5, g5, f5, l5, xt5, ly5);
    
    VSP<float> cave = pyroSphere(noiseGrid, 0.5f, 0.7f, N5);
    cave = scale(cave, 2.0f);
    cave = translate(cave, Vector(-2.2, -0.3, -2.2));
    
    float r6 = 0.7;
    float g6 = 0.7;
    float f6 = 1.0;
    float l6 = 2.0;
    openvdb::Vec3s xt6(0,0,0);
    int ly6 = 7;

    NoiseParams N6 = noiseParams(r6, g6, f6, l6, xt6, ly6);

    VSP<float> caveEntrance = pyroSphere(noiseGrid, 0.5f, 0.7f, N6);
    caveEntrance = scale(caveEntrance, 0.9f);
    caveEntrance = translate(caveEntrance, Vector(-1.2, -0.3, -1.5));

    cave = Cutout(cave, caveEntrance);

    VSP<float> caveSpout = pyroSphere(noiseGrid, 0.5f, 0.7f, N6);
    caveSpout = scale(caveSpout, 0.8f);
    caveSpout = translate(caveSpout, Vector(-2.2, 0.9, -2.2));

    cave = Cutout(cave, caveSpout);

    std::cout << "Done!" << std::endl;

    // -------------------------------------------------------

    // ---------
    // Monument
    // ---------

    std::cout << "Creating monument. . ." << std::endl;

    MeshSP monumentMesh = mesh();
    monumentMesh->loadObj("models/easter_island_head/source/Moai/easter_island_head.obj");
    
    float monumentSize = 0.01;
    VGSP<openvdb::FloatGrid> monumentGrid = grid<openvdb::FloatGrid>();
    monumentGrid->initLevelSet(createLevelSet(monumentMesh, monumentSize));
    
    VSP<float> griddedMonument = gridField<openvdb::FloatGrid, float>(monumentGrid);
    griddedMonument = -griddedMonument;
    griddedMonument = rotate(griddedMonument, -51,  Vector(1,0,0));
    griddedMonument = rotate(griddedMonument,  114.771, Vector(0,1,0));
    griddedMonument = rotate(griddedMonument,  11.614,  Vector(0,0,1));
    griddedMonument = translate(griddedMonument, Vector(3.06, -0.151, 2.553));

    std::cout << "Done!" << std::endl;

    // -------------------------------------------------------

    // ------------
    // Land bridge
    // ------------

    std::cout << "Creating land bridge. . ." << std::endl;

    VSP<float> landBridge = torus(1.5f, 0.25f, Vector(0,1,0));
    landBridge = rotate(landBridge, 90.0f * M_PI / 180.0, Vector(1,0,0));
    landBridge = rotate(landBridge, -45.0f * M_PI / 180.0, Vector(0,1,0));
    landBridge = translate(landBridge, Vector(0, -1.271, 1.421));

    float r7 = 0.8;
    float g7 = 0.8;
    float f7 = 8.0;
    float l7 = 3.0;
    openvdb::Vec3s xt7(0,0,0);
    int ly7 = 7;

    NoiseParams N7 = noiseParams(r7, g7, f7, l7, xt7, ly7);
    landBridge = landBridge + (constant(4.0f) * noise(noiseGrid, N6));

    std::cout << "Done!" << std::endl;

    // -------------------------------------------------------

    // --------
    // Bunnies
    // --------

    std::cout << "Creating bunnies. . ." << std::endl;

    MeshSP bunny1Mesh = mesh();
    bunny1Mesh->loadObj("models/bunnyFixed/bunny_fixed.obj");

    float bunny1VxSize = 0.01;
    VGSP<openvdb::FloatGrid> bunny1Grid = grid<openvdb::FloatGrid>();
    bunny1Grid->initLevelSet(createLevelSet(bunny1Mesh, bunny1VxSize));
    
    VSP<float> griddedbunny1 = gridField<openvdb::FloatGrid, float>(bunny1Grid);
    griddedbunny1 = -griddedbunny1;
    griddedbunny1 = scale(griddedbunny1, 0.1);
    griddedbunny1 = translate(griddedbunny1, Vector(-2.708, -0.048, 0));
    
    MeshSP bunny2Mesh = mesh();
    bunny2Mesh->loadObj("models/bunnyFixed/bunny_fixed.obj");

    float bunny2VxSize = 0.01;
    VGSP<openvdb::FloatGrid> bunny2Grid = grid<openvdb::FloatGrid>();
    bunny2Grid->initLevelSet(createLevelSet(bunny2Mesh, bunny2VxSize));
    
    VSP<float> griddedbunny2 = gridField<openvdb::FloatGrid, float>(bunny2Grid);
    griddedbunny2 = -griddedbunny2;
    griddedbunny2 = scale(griddedbunny2, 0.1);
    griddedbunny2 = rotate(griddedbunny2, -41.618 * M_PI / 180.0f, Vector(0,1,0));
    griddedbunny2 = translate(griddedbunny2, Vector(1.735, -0.132, 0));
    
    MeshSP bunny3Mesh = mesh();
    bunny3Mesh->loadObj("models/bunnyFixed/bunny_fixed.obj");

    float bunny3VxSize = 0.01;
    VGSP<openvdb::FloatGrid> bunny3Grid = grid<openvdb::FloatGrid>();
    bunny3Grid->initLevelSet(createLevelSet(bunny3Mesh, bunny3VxSize));
    
    VSP<float> griddedbunny3 = gridField<openvdb::FloatGrid, float>(bunny3Grid);
    griddedbunny3 = -griddedbunny3;
    griddedbunny3 = scale(griddedbunny3, 0.1);
    griddedbunny3 = rotate(griddedbunny3, 37.785 * M_PI / 180.0f, Vector(0,1,0));
    griddedbunny3 = translate(griddedbunny3, Vector(-0.269, -1.137, 3.508));
    
    MeshSP bunny4Mesh = mesh();
    bunny4Mesh->loadObj("models/bunnyFixed/bunny_fixed.obj");

    float bunny4VxSize = 0.01;
    VGSP<openvdb::FloatGrid> bunny4Grid = grid<openvdb::FloatGrid>();
    bunny4Grid->initLevelSet(createLevelSet(bunny4Mesh, bunny4VxSize));
    
    VSP<float> griddedbunny4 = gridField<openvdb::FloatGrid, float>(bunny4Grid);
    griddedbunny4 = -griddedbunny4;
    griddedbunny4 = scale(griddedbunny4, 0.1);
    griddedbunny4 = rotate(griddedbunny4, -29.264 * M_PI / 180.0f, Vector(0,1,0));
    griddedbunny4 = translate(griddedbunny4, Vector(1.267, -0.131, -2.116));

    MeshSP bunny5Mesh = mesh();
    bunny5Mesh->loadObj("models/bunnyFixed/bunny_fixed.obj");

    float bunny5VxSize = 0.01;
    VGSP<openvdb::FloatGrid> bunny5Grid = grid<openvdb::FloatGrid>();
    bunny5Grid->initLevelSet(createLevelSet(bunny5Mesh, bunny5VxSize));
    
    VSP<float> griddedbunny5 = gridField<openvdb::FloatGrid, float>(bunny5Grid);
    griddedbunny5 = -griddedbunny5;
    griddedbunny5 = scale(griddedbunny5, 0.1);
    griddedbunny5 = rotate(griddedbunny5, 59.979 * M_PI / 180.0f, Vector(0,1,0));
    griddedbunny5 = translate(griddedbunny5, Vector(-1.643, -0.717, 2.791));

    std::cout << "Done!" << std::endl;
   
    // -------------------------------------------------------
    
    // --------
    // Terrain
    // --------
    std::cout << "Loading terrain mesh. . ." << std::endl;

    MeshSP soilMesh = mesh();
    soilMesh->loadObj("models/soil/soil.obj");
    
    float soilSize = 0.01;
    VGSP<openvdb::FloatGrid> soilGrid = grid<openvdb::FloatGrid>();
    soilGrid->initLevelSet(createLevelSet(soilMesh, soilSize));
    
    VSP<float> griddedSoil = gridField<openvdb::FloatGrid, float>(soilGrid);
    griddedSoil = -griddedSoil;
    griddedSoil = scale(griddedSoil, 1.02);
    griddedSoil = translate(griddedSoil, Vector(0, -0.01, 0));

    MeshSP grassMesh = mesh();
    grassMesh->loadObj("models/grass/grass.obj");

    float grassSize = 0.01;
    VGSP<openvdb::FloatGrid> grassGrid = grid<openvdb::FloatGrid>();
    grassGrid->initLevelSet(createLevelSet(grassMesh, grassSize));
    
    VSP<float> griddedGrass = gridField<openvdb::FloatGrid, float>(grassGrid);
    griddedGrass = -griddedGrass;
    griddedGrass = translate(griddedGrass, Vector(0, 0.05, 0));
    griddedGrass = Cutout(griddedGrass, griddedSoil);
    griddedGrass = Cutout(griddedGrass, cave);
    griddedGrass = Cutout(griddedGrass, griddedMonument);
    griddedGrass = Cutout(griddedGrass, landBridge);
    griddedGrass = Cutout(griddedGrass, griddedbunny1);
    griddedGrass = Cutout(griddedGrass, griddedbunny2);
    griddedGrass = Cutout(griddedGrass, griddedbunny3);
    griddedGrass = Cutout(griddedGrass, griddedbunny4);
    griddedGrass = Cutout(griddedGrass, griddedbunny5);

    std::cout << "Done!" << std::endl;

    // -------------------------------------------------------
    
    // ----------
    // Materials
    // ----------

    VSP<openvdb::Vec3s> brown_material      = constant(openvdb::Vec3s(0.1061, 0.0587, 0.0071));
    VSP<openvdb::Vec3s> grass_material      = constant(openvdb::Vec3s(0.0624, 0.2007, 0.0555));
    VSP<openvdb::Vec3s> stone_material      = constant(openvdb::Vec3s(0.05, 0.05, 0.05));
    VSP<openvdb::Vec3s> cream_material      = constant(openvdb::Vec3s(0.1, 0.0992, 0.0816));
    
    // -------------------------------------------------------
    
    // ------------------
    // Combining volumes
    // ------------------
    
    VSP<Color> output = constant(Color(0,0,0,0));
    
    VSP<float> combined = griddedSoil;
    combined = Union(combined, griddedGrass);
    combined = Union(combined, griddedMonument);
    combined = Union(combined, cave);
    combined = Union(combined, landBridge);
    combined = Union(combined, griddedbunny1);
    combined = Union(combined, griddedbunny2);
    combined = Union(combined, griddedbunny3);
    combined = Union(combined, griddedbunny4);
    combined = Union(combined, griddedbunny5);

    output = output * mask(-griddedSoil) + toColor(brown_material) * mask(griddedSoil);
    output = output * mask(-cave) + toColor(brown_material) * mask(cave);
    output = output * mask(-griddedMonument) + toColor(stone_material) * mask(griddedMonument);
    output = output * mask(-landBridge) + toColor(brown_material) * mask(landBridge);
    output = output * mask(-griddedbunny1) + toColor(cream_material) * mask(griddedbunny1);
    output = output * mask(-griddedbunny2) + toColor(cream_material) * mask(griddedbunny2);
    output = output * mask(-griddedbunny3) + toColor(cream_material) * mask(griddedbunny3);
    output = output * mask(-griddedbunny4) + toColor(cream_material) * mask(griddedbunny4);
    output = output * mask(-griddedbunny5) + toColor(cream_material) * mask(griddedbunny5);
    output = output * mask(-griddedGrass)  + toColor(grass_material) * mask(griddedGrass);
    
    // -------------------------------------------------------

    // -------
    // Lights
    // -------

    // Create Deep Shadow Maps
    std::cout << "Creating Deep Shadow Maps. . ." << std::endl;
    
    float DSMGridDim     = 50;
    float DSMVxSize      = 0.1;
    float DSMDg          = 0.0;
    openvdb::CoordBBox DSMBBox = openvdb::CoordBBox(openvdb::Coord(-DSMGridDim, -DSMGridDim, -DSMGridDim),
                                                    openvdb::Coord( DSMGridDim,  DSMGridDim,  DSMGridDim));

    Light key = pointLight(Vector(1,5,1), Color(1, 1, 1, 0.0));
    key->setKappa(1.0);
    key->setDs(0.01);
    key->createDSM(mask(combined), DSMBBox, DSMVxSize, DSMDg);
    
    std::cout << "Key light done!" << std::endl;

    Light caveFire = pointLight(Vector(-2.2, -0.3, -2.2), Color(1, 0.75, 0.1, 0.0));
    caveFire->setKappa(1.0);
    caveFire->setDs(0.01);
    caveFire->createDSM(mask(combined), DSMBBox, DSMVxSize, DSMDg);

    std::cout << "Cave Fire done!" << std::endl;

    // -------------------------------------------------------

    _volumes.push_back(clamp(combined * constant(600.0f), 0.0f, 10.0f));
    _materials.push_back(output);
    _lights.push_back(key);
    _lights.push_back(caveFire);

    // Scene initialized
    _initialized = true;

}

void Scene::setupCamera(float zdist)
{
    std::shared_ptr<Camera> cam = std::make_shared<Camera>();
    
    Vector pos = Vector(0,8,zdist);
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