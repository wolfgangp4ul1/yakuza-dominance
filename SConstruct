
# Create our initial build environment.
local_env = Environment(tools=["default"], PLATFORM="")

# Clone it so godot-cpp can configure its own build.
env = local_env.Clone()

# Configure Godot C++ bindings for Godot 4.7.
env = SConscript(
    "godot-cpp/SConstruct",
    {
        "api_version": "4.7",
        "env": env
    }
)

# Locate our C++ source files.
env.Append(CPPPATH=["cpp/", "cpp/core/"])
sources = Glob("cpp/*.cpp") + Glob("cpp/**/*.cpp")

# Name our extension.
libname = "yakuza_dominance"

# Generate the platform-specific library filename.
suffix = env["suffix"].replace(".dev", "").replace(".universal", "")

lib_filename = "{}{}{}{}".format(
    env.subst("$SHLIBPREFIX"),
    libname,
    suffix,
    env.subst("$SHLIBSUFFIX")
)

# Compile the extension.
library = env.SharedLibrary(
    "build/{}/{}".format(env["platform"], lib_filename),
    source=sources
)

# Copy it into the Godot project.
copy = env.Install(
    "project/bin/{}/".format(env["platform"]),
    library
)

# Set the default build targets.
Default(library, copy)
