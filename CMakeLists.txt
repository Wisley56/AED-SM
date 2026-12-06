cmake_minimum_required(VERSION 3.16)
project(EduStream CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- GStreamer ----------
# No Windows o instalador MSVC do GStreamer cria a variável de ambiente
# GSTREAMER_1_0_ROOT_MSVC_X86_64 (ex: C:\Program Files\gstreamer\1.0\msvc_x86_64\)
set(GST_ROOT $ENV{GSTREAMER_1_0_ROOT_MSVC_X86_64})
if(NOT GST_ROOT)
    message(FATAL_ERROR "GStreamer nao encontrado. Instale o runtime + development (MSVC 64-bit).")
endif()

set(GST_INCLUDES
    ${GST_ROOT}/include/gstreamer-1.0
    ${GST_ROOT}/include/glib-2.0
    ${GST_ROOT}/lib/glib-2.0/include
)
set(GST_LIBS
    ${GST_ROOT}/lib/gstreamer-1.0.lib
    ${GST_ROOT}/lib/gstapp-1.0.lib
    ${GST_ROOT}/lib/gobject-2.0.lib
    ${GST_ROOT}/lib/glib-2.0.lib
)

# ---------- OpenCV ----------
# Aponte OpenCV_DIR para a pasta build do OpenCV (ex: C:\opencv\build)
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui)

# ---------- código comum ----------
add_library(comum STATIC
    src/comum/Barramento.cpp
    src/comum/ContadorFps.cpp
    src/comum/FrameOpenCV.cpp
)
target_include_directories(comum PUBLIC ${GST_INCLUDES} ${OpenCV_INCLUDE_DIRS})
target_link_libraries(comum PUBLIC ${GST_LIBS} ${OpenCV_LIBS})

# ---------- executáveis ----------
add_executable(edustream-tx src/transmissor/main.cpp)
target_link_libraries(edustream-tx PRIVATE comum)

add_executable(edustream-rx src/receptor/main.cpp)
target_link_libraries(edustream-rx PRIVATE comum)
