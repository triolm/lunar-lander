#include "CS3113/Entity.h"
#include "CS3113/Fuelbar.h"

struct GameState
{
    Entity *leaf;
    Entity* bg;
    Entity* message;
    Entity acorns[100];
    size_t nAcorns = 0;
    Fuelbar *fuelBar;
    float fuel = 100;
    Map *map;
    std::vector<Entity*> winds;

};

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr char    BG_COLOUR[]      = "#011627";
constexpr Vector2 ORIGIN           = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
                  ATLAS_DIMENSIONS = { 6, 8 };

constexpr int   NUMBER_OF_TILES         = 20,
                NUMBER_OF_BLOCKS        = 3;
constexpr float TILE_DIMENSION          = 75.0f/2.3,
                // in m/ms², since delta time is in ms
                // ACCELERATION_OF_GRAVITY = 5.0f,
                FIXED_TIMESTEP          = 1.0f / 60.0f,
                END_GAME_THRESHOLD      = 800.0f;

constexpr int LEVEL_WIDTH  = 31,
              LEVEL_HEIGHT = 19;

float windCounter;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;


GameState gState;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

unsigned int gLevelData[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 4, 0, 0, 0, 4, 4, 0, 0, 0, 4, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
};


void dropAcorn(){
    if(gState.nAcorns >= 100) return;
    gState.acorns[gState.nAcorns] = Entity({(float)GetRandomValue(0, SCREEN_WIDTH), 0.0f},{146*.1,214*.1}, "assets/game/acorn.png",NPC);
    
    gState.acorns[gState.nAcorns].setAcceleration({0.0f, 800* ACCELERATION_OF_GRAVITY});

    gState.acorns[gState.nAcorns].setAngle(GetRandomValue(-90, 90));
    // don't question this please!! nothing to see here!!
    gState.acorns[gState.nAcorns].setTexture("assets/game/acorn.png");

    ++gState.nAcorns;
}

void addWind(){
    float angle = (gState.leaf->getAngle() - 90 + GetRandomValue(-60, 60)) * 0.0174533f;

    gState.winds.push_back(new Entity(
        { 
            gState.leaf->getPosition().x - cos(angle)*50,
            gState.leaf->getPosition().y - sin(angle)*50,
        },{227*.1,194*.1}, "assets/game/wind.png",PARTICLE));
    gState.winds.back()->setVelocity({cos(angle)*50,sin(angle)*50});
    gState.winds.back()->setAngle(GetRandomValue(0,360));
}


void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Lunar Lander");

    gState.bg = new Entity({SCREEN_WIDTH/2, SCREEN_HEIGHT/2},{SCREEN_WIDTH, SCREEN_HEIGHT}, "assets/game/bg.png",NONE);


    gState.message = new Entity({SCREEN_WIDTH/2, SCREEN_HEIGHT/2},{SCREEN_WIDTH, SCREEN_HEIGHT}, "assets/game/die.png",NONE);
    gState.message->deactivate();

    std::map<Direction, std::vector<int>> animationAtlas = {{RIGHT, {0,1,2,3,4,5,6,7,8}}};
    gState.fuelBar = new Fuelbar({1367*.15 / 2 + 10,200*.15 / 2 + 10}, {1367*.15, 200*.15}, "assets/game/fuel.png", ATLAS, {9,1}, animationAtlas, NONE);
    
    
    std::map<Direction, std::vector<int>> leafAnimationAtlas = {{RIGHT, {0,1,2,3}}};
    gState.leaf = new Entity({SCREEN_WIDTH/2, SCREEN_HEIGHT/8},{297*.1,474*.1}, "assets/game/leaf.png",ATLAS,{1,4}, leafAnimationAtlas, PLAYER);
    gState.leaf->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});
    gState.leaf->setColliderDimensions({gState.leaf->getScale().x*.9f,gState.leaf->getScale().y*.5f});
    gState.leaf->setVelocity({10, 10});


    gState.acorns[gState.nAcorns] =  Entity({(float)GetRandomValue(0, SCREEN_WIDTH), 3* SCREEN_HEIGHT/4},{303*.1,359*.1}, "assets/game/mushroom.png",PLATFORM);
    gState.acorns[gState.nAcorns].setAcceleration({0.0f, 800* ACCELERATION_OF_GRAVITY});
    // just don't ask
    gState.acorns[gState.nAcorns].setTexture("assets/game/mushroom.png");
    ++gState.nAcorns;
    gState.acorns[gState.nAcorns] =  Entity({(float)GetRandomValue(0, SCREEN_WIDTH), 3* SCREEN_HEIGHT/4},{303*.1,359*.1}, "assets/game/mushroom.png",PLATFORM);
    gState.acorns[gState.nAcorns].setAcceleration({0.0f, 800* ACCELERATION_OF_GRAVITY});
    // please don't ask
    gState.acorns[gState.nAcorns].setTexture("assets/game/mushroom.png");
    ++gState.nAcorns;


    // dropAcorn();

    gState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) gLevelData, // grid data
        "assets/game/tileset.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        4, 1,                        // texture cols & rows
        ORIGIN                       // in-game origin
    );

    SetTargetFPS(FPS);
}

void processInput() 
{
    gState.leaf->resetRotate();
    gState.leaf->resetMovement();
    if(gState.fuel >= 0){
        if      (IsKeyDown(KEY_W) ) { 
            gState.leaf->thrust();
        }
        if      (IsKeyDown(KEY_A)) gState.leaf->rotateLeft();
        else if (IsKeyDown(KEY_D)) gState.leaf->rotateRight();
    }


    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{

    if(gState.leaf->getWon() != NOTYET) return;
    // Delta time
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if(gState.leaf->isThrusting()) {
        windCounter += deltaTime * 10;
        if(windCounter > 1) {
            addWind();
            windCounter = 0;
        }
        gState.fuel -= deltaTime * 5;
    }
    // printf("%f\n", gState.fuel);

    gState.leaf->update(deltaTime,nullptr, gState.map, gState.acorns, gState.nAcorns);
    gState.fuelBar->update(deltaTime, nullptr, nullptr, nullptr, 0);

    if(gState.leaf->getWon() == YES) {
        gState.message->activate();
        gState.message->setTexture("assets/game/congrat.png");
        return;
    }
    if(gState.leaf->getWon() == NO) {
        gState.message->activate();
        gState.message->setTexture("assets/game/die.png");
        return;
    }
    if(gState.leaf->getWon() == MAYBE) {
        gState.message->activate();
        gState.message->setTexture("assets/game/idk.png");
        return;
    }

    // printf("%i\n", windCounter);

    for(size_t i = 0; i < gState.nAcorns; ++i)
        gState.acorns[i].update(deltaTime, nullptr, gState.map, gState.acorns, gState.nAcorns);
    
    if(ticks / 3 > gState.nAcorns) dropAcorn();
    // printf("%f\n", ticks);

    for(size_t i = gState.winds.size(); i > 0;--i)
        if(gState.winds[i-1]->getOpacity() < 0) {
            delete gState.winds[i-1];
            gState.winds.erase(gState.winds.begin() + i - 1);
        }

    for(size_t i = 0; i < gState.winds.size(); ++i)
        gState.winds[i]->update(deltaTime, nullptr, nullptr, nullptr, 0);


    
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    gState.bg->render();
    gState.fuelBar->render(gState.fuel);


    gState.leaf->render();


    for(size_t i = 0; i < gState.nAcorns; ++i)
        gState.acorns[i].render();


    for(size_t i = 0; i < gState.winds.size(); ++i)
        gState.winds[i]->render();

    // gState.leaf->displayCollider();
    // gState.map->render();
   
    gState.message->render();

    EndDrawing();
}

void shutdown() 
{
    
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}