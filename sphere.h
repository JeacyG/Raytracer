#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "utils.h"

class sphere : public hittable {
public:
    sphere(const vec3& center, const double radius, const shared_ptr<material>& mat)
        : center(center), radius(fmax(0, radius)), mat(mat) {}

    bool hit(const ray& r, const interval& ray_t, hit_record& rec) const override {
        const vec3 oc = center - r.origin();
        const double a = r.direction().length_squared();
        const double h = dot(r.direction(), oc);
        const double c = oc.length_squared() - radius * radius;
        const double discriminant = h * h - a * c;

        if (discriminant < 0)
            return false;

        const double sqrtd = sqrt(discriminant);

        double root = (h - sqrtd) / a;
        if (root <= ray_t.min || ray_t.max <= root) {
            root = (h + sqrtd) / a;
            if (root <= ray_t.min || ray_t.max <= root)
                return false;
        }

        rec.t = root;
        rec.p = r.at(rec.t);
        const vec3 outward_normal = (rec.p - center) / radius;
        rec.set_face_normal(r, outward_normal);
        rec.mat = mat;

        return true;
    }

private:
    vec3 center;
    double radius;
    shared_ptr<material> mat;
};

#endif //SPHERE_H
