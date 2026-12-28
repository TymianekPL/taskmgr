cmake_minimum_required(VERSION 4.5)

project(TaskManager LANGUAGES CXX)
add_executable(tskmgr)
target_compile_features(tskmgr PRIVATE cxx_std_23)
set_target_properties(tskmgr PROPERTIES
   CXX_EXTENSIONS OFF
   WIN32_EXECUTABLE ON
)
target_compile_definitions(tskmgr PRIVATE _UNICODE UNICODE)

target_sources(tskmgr
   PRIVATE
      src/main.cpp
   PRIVATE
      FILE_SET CXX_MODULES FILES
         src/ui/Window.ixx
         src/ui/MainWindow.ixx
         src/compat/dll.ixx
         src/compat/win32.ixx
         src/ui/Component.ixx
         src/ui/components/Base.ixx
         src/ui/components/Window.ixx
         src/ui/components/Label.ixx
         src/ui/utils/FontManager.ixx
)
