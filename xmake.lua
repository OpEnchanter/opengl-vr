add_rules("mode.debug", "mode.release")

add_requires("glfw", "glad", "glm")

target("opengl-project")
    set_kind("binary")
    add_files("src/*.cpp")

    after_build(function (target)
        import("core.base.option")
        -- Copies all .glsl files from src/ to the output directory
        os.cp("$(projectdir)/src/*.glsl", target:targetdir())
    end)

    add_packages("glfw", "glad", "glm")