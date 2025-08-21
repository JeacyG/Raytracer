cmake_minimum_required(VERSION 3.30)
project(Raytracer)

set(CMAKE_CXX_STANDARD 20)

add_executable(Raytracer main.cpp
        color.h
        vec3.h
        ray.h
        hittable.h
        sphere.h
        hittable_list.h
        utils.h
        interval.h
        camera.h
        material.h)
