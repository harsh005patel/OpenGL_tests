# Geometry along the Catmull-ROM Spline

A C++ graphics assignment that generates and renders a textured ribbon
along a spline using OpenGL.

## Project overview

The application takes 2D control points from `Input/points.txt`, width and texture image as input. It interpolates a smooth Catmull–Rom spline, generates ribbon geometry of the specified width along the curve, maps a texture onto the ribbon, and renders the final textured spline ribbon in an OpenGL window.

## How the spline geometry is created

1.  **Load control points** from `Input/points.txt`.
2.  **Interpolate the curve** using Catmull--Rom spline interpolation.
    Neighboring control points define each segment, producing a smooth
    curve through the points.
3.  **Sample the spline** at intervals to obtain positions along the
    curve.
4.  **Calculate ribbon edges.** Nearby curve samples estimate the
    tangent. A perpendicular normal is used to offset each centerline
    sample left and right by half the ribbon width.
5.  **Build the mesh.** Two vertices are stored for each sample.
    Adjacent vertex pairs are connected into triangles with an index
    buffer.
6.  **Map the texture.** Texture coordinates span the ribbon width and
    repeat along its length.
7.  **Render.** OpenGL draws the indexed mesh using vertex and fragment
    shaders.

## Features

-   Catmull--Rom spline interpolation from input control points
-   Ribbon geometry with adjustable width
-   Texture mapping along the spline ribbon
-   OpenGL rendering with vertex and index buffers
-   Image loading for texture files

## Project / solution directory

The following reflects the repository and Visual Studio Solution
Explorer structure shown during development. Local/generated folders
such as `.git`, `.vs`, and `x64` may not be required to build the
project.

``` text
Project2/
├── Header Files/
│   ├── EBO.h
│   ├── shaderClass.h
│   ├── Spline.h
│   ├── Texture.h
│   ├── VAO.h
│   └── VBO.h
│
├── Resource Files/
│   ├── Input/
│   │   ├── girl2.png
│   │   ├── points.txt
│   │   └── road.png
│   ├── Source/
│   │   ├── default.frag
│   │   └── default.vert
│   └── Texures/
│       └── girl.png
│
├── Source Files/
│   ├── EBO.cpp
│   ├── glad.c
│   ├── main.cpp
│   ├── shaderClass.cpp
│   ├── Spline.cpp
│   ├── stb.cpp
│   ├── Texture.cpp
│   ├── VAO.cpp
│   └── VBO.cpp
│
└── README.md
```

## Technologies and resources

-   **C++** --- application and geometry implementation
-   **OpenGL** --- graphics rendering API
-   **GLFW** --- window creation, OpenGL context, and input handling
-   **GLAD** --- OpenGL function loader
-   **stb_image** --- image loading for textures
-   **GLSL** --- vertex and fragment shaders
-   **Visual Studio** --- solution and project configuration (`.sln`,
    `.vcxproj`)

The shown project uses a Visual Studio solution. A `CMakeLists.txt` was
not visible in the provided directory screenshots, so this README does
not claim a CMake build. Add GLM only if it is actually
included/configured in your project.

## Build and run

1.  Clone or download the repository.
2.  Open `Project2.sln` in Visual Studio.
3.  Select the configured build configuration (such as **Debug**) and
    platform (**x64**).
4.  Confirm dependency include paths and library/linker settings are
    configured.
5.  Build and run the solution.
6.  Ensure the working directory points to the folder containing the
    expected `Input` directory, so relative paths such as
    `Input/points.txt` and texture paths can be found.

If the control points or textures cannot be loaded, check **Project
Properties → Debugging → Working Directory**.

## Inputs and output

-   **Control points:** `Input/points.txt`
-   **Textures:** image files in `Input/` or the texture directory
    configured in the project
-   **Output:** an OpenGL window displaying the textured spline ribbon

## Learning resources

I followed tutorials by **Victor Gordan** to learn the OpenGL setup and
rendering workflow and used them as a learning resource while developing
this project.

