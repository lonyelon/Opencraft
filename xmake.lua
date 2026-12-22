set_languages("c++23")
add_rules("mode.debug")
target("Opencraft")
  set_kind("binary")
  add_files("src/**.cpp", "src/**.cppm", "lib/src/**.cpp")
  add_includedirs("src", "lib/include")
  add_syslinks("glfw",
               "GL",
               "GLU",
               "dl",
               "m",
               "pthread",
               "noise-static",
               "lz4")
