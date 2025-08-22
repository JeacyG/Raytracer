#ifndef CAMERA_H
#define CAMERA_H

#include <mutex>
#include <thread>

#include "utils.h"
#include "hittable.h"
#include "material.h"

class camera {
public:

    camera() : image_width(1920), image_height(1080) {}
    camera(const int width, const int height) : image_width(width), image_height(height) {}

    int samples_per_pixel = 100;
    int max_depth = 16;
    double vfov = 90;
    vec3 lookfrom = vec3(0, 0, 0);
    vec3 lookat = vec3(0, 0, -1);
    vec3 vup = vec3(0, 1, 0);

    double defocus_angle = 0;
    double focus_dist = 10;

    void render(const hittable& world) {
        initialize();

        framebuffer.resize(image_height);

        int num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) {
            num_threads = 4;
        }

        std::vector<std::thread> threads;
        for (int i = 0; i < num_threads; i++) {
            threads.emplace_back(&camera::render_row, this, std::ref(world), i, num_threads);
        }

        for (auto& thread : threads) {
            thread.join();
        }

        std::ofstream image("image.ppm");
        image << "P3\n" << image_width << " " << image_height << "\n255\n";
        for (int y = 0; y < image_height; y++) {
            image << framebuffer[y];
        }

        image.close();
    }

private:

    void initialize() {
        pixel_samples_scale = 1.0 / samples_per_pixel;
        center = lookfrom;

        const double theta = degrees_to_radians(vfov);
        const double h = tan(theta / 2);
        const double viewport_height = 2 * h * focus_dist;
        const double viewport_width = viewport_height * (double(image_width)/image_height);

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        const vec3 viewport_u = viewport_width * u;
        const vec3 viewport_v = viewport_height * -v;

        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        const vec3 viewport_upper_left = center - (focus_dist * w) - viewport_u/2 - viewport_v/2;
        pixel0_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        const double defocus_radius = focus_dist * tan(degrees_to_radians(defocus_angle / 2));
        defocus_disk_u = u * defocus_radius;
        defocus_disk_v = v * defocus_radius;
    }

    void render_row(const hittable& world, const int thread_id, const int num_threads) {
        for (int y = thread_id; y < image_height; y += num_threads) {
            std::ostringstream row_stream;

            for (int x = 0; x < image_width; x++) {
                vec3 pixel_color(0, 0, 0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(x, y);
                    pixel_color += ray_color(r, max_depth, world);
                }
                write_color(row_stream, pixel_samples_scale * pixel_color);
            }
            framebuffer[y] = row_stream.str();

            const int done = ++rows_done;
            if (done % 10 == 0 || done == image_height) {
                const int percentage = int(double(done) / image_height * 100.0);
                std::lock_guard<std::mutex> lock(cout_mutex);
                std::cout << "\rRaytracer: " << percentage << "%" << std::flush;
            }
        }
    }

    ray get_ray(const int x, const int y) const {
        const vec3 offset = sample_square();
        const vec3 pixel_sample = pixel0_loc
                            + ((x + offset.x()) * pixel_delta_u)
                            + ((y + offset.y()) * pixel_delta_v);

        const vec3 ray_origin = (defocus_angle <= 0) ? center : defocus_disk_sample();
        const vec3 ray_direction = pixel_sample - ray_origin;

        return ray(ray_origin, ray_direction);
    }

    static vec3 sample_square() {
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }

    vec3 defocus_disk_sample() const {
        const vec3 p = random_in_unit_disk();
        return center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
    }

    static vec3 ray_color(const ray& r, const int depth, const hittable& world) {
        if (depth <= 0)
            return vec3(0, 0, 0);

        hit_record rec;
        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray scattered;
            vec3 attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered)) {
                return attenuation * ray_color(scattered, depth - 1, world);
            }
            return vec3(0, 0, 0);
        }

        const vec3 dir = unit_vector(r.direction());
        const double a = 0.5 * (dir.y() + 1.0);
        return (1.0 - a) * vec3(1.0, 1.0, 1.0) + a * vec3(0.5, 0.7, 1.0);
    }

    int image_width = 0;
    int image_height = 0;
    double pixel_samples_scale = 0.0;
    vec3 center;
    vec3 pixel0_loc;
    vec3 pixel_delta_u;
    vec3 pixel_delta_v;
    vec3 u, v, w;
    vec3 defocus_disk_u;
    vec3 defocus_disk_v;

    std::vector<std::string> framebuffer;
    std::atomic<int> rows_done {0};
    std::mutex cout_mutex;
};

#endif //CAMERA_H
