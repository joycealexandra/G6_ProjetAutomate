cmake_minimum_required(VERSION 4.3)
project(G6_ProjrtAutomate C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(G6_ProjrtAutomate
        G6_graphe.h
        G6_lecture.c
        G6_ordonnancement.c
        G6_main.c
        Trace/EXECUTION.c
        Fonctions/ORDONNANCEMENT.c
        Fonctions/matrice.c
        Fonctions/marges.c
)
