#include <chrono>

#include "utils.h"
#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

int main() {
    const auto start_time = std::chrono::high_resolution_clock::now();

    hittable_list world;

    auto material_ground = make_shared<lambertian>(vec3(0.8, 0.8, 0.0));
    auto material_center = make_shared<lambertian>(vec3(0.1, 0.2, 0.5));
    auto material_left   = make_shared<dielectric>(1.50);
    auto material_bubble = make_shared<dielectric>(1.00 / 1.50);
    auto material_right  = make_shared<metal>(vec3(0.8, 0.6, 0.2), 1.0);

    world.add(make_shared<sphere>(vec3( 0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(make_shared<sphere>(vec3( 0.0,    0.0, -1.2),   0.5, material_center));
    world.add(make_shared<sphere>(vec3(-1.0,    0.0, -1.0),   0.5, material_left));
    world.add(make_shared<sphere>(vec3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    world.add(make_shared<sphere>(vec3( 1.0,    0.0, -1.0),   0.5, material_right));

    camera cam(1280, 720);

    cam.vfov = 20;
    cam.defocus_angle = 10.0;
    cam.focus_dist    = 3.4;

    cam.lookfrom = vec3(-2,2,1);
    cam.lookat   = vec3(0,0,-1);
    cam.vup      = vec3(0,1,0);

    cam.render(world);

    const auto end_time = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "\nRender complete in " << elapsed.count() << " seconds.\n";

    std::system("start image.ppm");
    return 0;
}