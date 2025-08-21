#ifndef CAMERA_H
#define CAMERA_H

#include "utils.h"
#include "hittable.h"
#include "material.h"

class camera {
public:

    camera() : image_width(1920), image_height(1080) {}
    camera(const int width, const int height) : image_width(width), image_height(height) {}

    int samples_per_pixel = 512;
    int max_depth = 16;

    void render(const hittable& world) {
        initialize();

        std::ofstream image("image.ppm");

        image << "P3\n" << image_width << " " << image_height << "\n255\n";

        for (int y = 0; y < image_height; y++) {
            const int percentage = int(double(y) / image_height * 100.0);
            std::cout << "\rRaytracer: " << std::flush << percentage << "%" << std::flush;
            for (int x = 0; x < image_width; x++) {
                vec3 pixel_color(0, 0, 0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(x, y);
                    pixel_color += ray_color(r, max_depth, world);
                }
                write_color(image, pixel_samples_scale * pixel_color);
            }
        }

        image.close();
    }

private:

    void initialize() {
        constexpr double focal_length = 1.0;
        constexpr double viewport_height = 2.0;
        const double viewport_width = viewport_height * (double(image_width)/image_height);
        center = vec3(0, 0, 0);

        const vec3 viewport_u = vec3(viewport_width, 0, 0);
        const vec3 viewport_v = vec3(0, -viewport_height, 0);

        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        pixel_samples_scale = 1.0 / samples_per_pixel;

        const vec3 viewport_upper_left = center - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
        pixel0_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
    }

    ray get_ray(const int x, const int y) const {
        const vec3 offset = sample_square();
        const vec3 pixel_sample = pixel0_loc
                            + ((x + offset.x()) * pixel_delta_u)
                            + ((y + offset.y()) * pixel_delta_v);

        const vec3 ray_origin = center;
        const vec3 ray_direction = pixel_sample - ray_origin;

        return ray(ray_origin, ray_direction);
    }

    static vec3 sample_square() {
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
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
};

#endif //CAMERA_H
