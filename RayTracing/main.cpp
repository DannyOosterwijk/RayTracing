#include "Precomp.h"

namespace Key {
    enum Keys {
        a = 4, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z,
        space = 44,
        rightArrow = 79,
        leftArrow = 80,
        downArrow = 81,
        upArrow = 82,
    };
}

float horizontal = 0;
float forward = 0;

Primitive* primitives[20];
Light* light;

void UpdateScreen(SDL_Texture* texture, SDL_Renderer* renderer, Scene* scene);
void DestroySDLAndHeapComponents(SDL_Window* window, SDL_Texture* texture, SDL_Renderer* renderer, Scene* scene);
void KeyDown(int key);
void KeyUp(int key);

int main(int argc, char** argv) {
    Camera* camera = new Camera(-Vector3(0,0,2), 2, 1, 2);

    // Materials //
    Mat::Material red = Mat::Material(Color(1, 0, 0));
    Mat::Material white = Mat::Material(Color(1, 1, 1));
    Mat::Material green = Mat::Material(Color(0, 1, 0));
    Mat::Material blue = Mat::Material(Color(0, 0, 1));

    Mat::Checker checker = Mat::Checker(Color(1, 1, 1), Color());
    Mat::Material glass = Mat::Material(Color(0, 0, 1), 0, true, 1.5f);
    Mat::Material reflective = Mat::Material(Color(0, 0, 1), 1, false, 0);
    Mat::Material reflectiveBlue = Mat::Material(Color(0, 0, 0.6f), 0.5f, false, 0);
    Mat::Material reflectiveGray = Mat::Material(Color(0.6f, 0.6f, 0.6f), 0.2f, false, 0);

    // Objects //
    primitives[0] = new Plane(Vector3(0, -2, 10), &checker, 100, 100, Vector3(0,1,0));
    primitives[1] = new Sphere(Vector3(3, -1, 7), &reflective, 1);
    primitives[2] = new Box(Vector3(-3, 0, 10), &reflectiveBlue, Vector3(2, 4, 2), 0);
    primitives[3] = new Box(Vector3(-0.7f, -1.5f, 13), &green, Vector3(1, 1, 1), 20);
    primitives[4] = new Box(Vector3(0.7f, -1.5f, 13), &blue, Vector3(1, 1, 1), -10);
    primitives[5] = new Box(Vector3(0.0f, -0.5f, 13), &red, Vector3(1, 1, 1), 45);
    primitives[6] = new Sphere(Vector3(0, 1, 7), &glass, 1);

    Primitive* lightObj = new Box(Vector3(-5, 4, -5), &red, Vector3(2, 2, 2));
    light = new ObjectLight(Vector3(-5, 5, -5), Color(1, 1, 1), 50, lightObj);

    Scene scene = Scene(primitives, light, camera, false);

    //initialize all SDL components needed to create the window
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("RayTracing", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCRWIDTH, SCRHEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, SCRWIDTH, SCRHEIGHT);    
    
    //wait for the application to be closed
    SDL_Event event;
    bool quit = false;
    while (!quit)
    {
        //reset the random function so all frames are the same
        srand(100);
        //render the frame and update the screen using the pixel array
        scene.RenderFrameUsingGrid();
        UpdateScreen(texture, renderer, &scene);

        //Detect User Input
        while(SDL_PollEvent(&event)) {
            switch (event.type)
            {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_KEYDOWN:
                KeyDown(event.key.keysym.scancode);
                break;
            case SDL_KEYUP:
                KeyUp(event.key.keysym.scancode);
                break;
            }
        }
        scene.camera->position += Vector3(horizontal, 0, forward);
    }
    //destroy all components that need to be destroyed at the end of the program
    DestroySDLAndHeapComponents(window, texture, renderer, &scene);
    return 0;
}

void KeyDown(int key) {
    if (key == Key::a) horizontal = -1;
    if (key == Key::d) horizontal = 1;
    if (key == Key::w) forward = 1;
    if (key == Key::s) forward = -1;
}
void KeyUp(int key) {
    if (key == Key::a) horizontal = 0;
    if (key == Key::d) horizontal = 0;
    if (key == Key::w) forward = 0;
    if (key == Key::s) forward = 0;
}

//update the texture and renderer
void UpdateScreen(SDL_Texture* texture, SDL_Renderer* renderer, Scene* scene) {
    SDL_UpdateTexture(texture, NULL, scene->pixels, SCRWIDTH * sizeof(Uint32));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

//destroy the pixels array, texture, renderer, window and quit sdl
void DestroySDLAndHeapComponents(SDL_Window* window ,SDL_Texture* texture, SDL_Renderer* renderer, Scene* scene) {
    delete[] scene->pixels;
    //delete[] pixels2;
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}