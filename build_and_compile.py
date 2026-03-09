import os
import subprocess
import shutil
import sys

# Configuration
DEPS_DIR = os.path.abspath("deps")
BUILD_DIR = os.path.abspath("build")
INSTALL_DIR = os.path.abspath("install")
PROJECT_DIR = os.path.abspath(".")

# Dependencies
LIBS = {
    "jsoncpp": "https://github.com/open-source-parsers/jsoncpp.git",
    "libjson-rpc-cpp": "https://github.com/cinemast/libjson-rpc-cpp.git"
}

def run_command(cmd, cwd=None, env=None):
    print(f"Running: {' '.join(cmd)}")
    result = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"Error: {result.stderr}")
        sys.exit(1)
    return result.stdout

def setup_dirs():
    for d in [BUILD_DIR, INSTALL_DIR]:
        if os.path.exists(d):
            shutil.rmtree(d)
        os.makedirs(d)
    if not os.path.exists(DEPS_DIR):
        os.makedirs(DEPS_DIR)

def build_jsoncpp():
    repo_dir = os.path.join(DEPS_DIR, "jsoncpp")
    build_dir = os.path.join(BUILD_DIR, "jsoncpp")
    os.makedirs(build_dir, exist_ok=True)
    
    if not os.path.exists(repo_dir):
        run_command(["git", "clone", "--depth", "1", LIBS["jsoncpp"], repo_dir])
    
    cmake_cmd = [
        "cmake",
        "-DCMAKE_INSTALL_PREFIX=" + INSTALL_DIR,
        "-DJSONCPP_WITH_POST_INSTALL_STEP=OFF",
        "-DBUILD_SHARED_LIBS=ON",
        "-DJSONCPP_WITH_TESTS=OFF",
        repo_dir
    ]
    run_command(cmake_cmd, cwd=build_dir)
    run_command(["make", "-j4"], cwd=build_dir)
    run_command(["make", "install"], cwd=build_dir)
    
    # Symlink for jsoncpp to match include <jsoncpp/json/json.h>
    jsoncpp_include = os.path.join(INSTALL_DIR, "include", "jsoncpp")
    if not os.path.exists(jsoncpp_include):
        os.makedirs(jsoncpp_include, exist_ok=True)
        # Link the internal json directory to jsoncpp/json
        src_json = os.path.join(INSTALL_DIR, "include", "json")
        dst_json = os.path.join(jsoncpp_include, "json")
        if os.path.exists(src_json) and not os.path.exists(dst_json):
            os.symlink(src_json, dst_json)

def build_libjsonrpccpp():
    repo_dir = os.path.join(DEPS_DIR, "libjson-rpc-cpp")
    build_dir = os.path.join(BUILD_DIR, "libjson-rpc-cpp")
    os.makedirs(build_dir, exist_ok=True)
    
    if not os.path.exists(repo_dir):
        run_command(["git", "clone", "--depth", "1", LIBS["libjson-rpc-cpp"], repo_dir])
    
    # Configure environment to find jsoncpp
    env = os.environ.copy()
    env["PKG_CONFIG_PATH"] = os.path.join(INSTALL_DIR, "lib", "pkgconfig") + ":" + env.get("PKG_CONFIG_PATH", "")
    env["CMAKE_PREFIX_PATH"] = INSTALL_DIR + ":" + env.get("CMAKE_PREFIX_PATH", "")
    
    cmake_cmd = [
        "cmake",
        "-DCMAKE_INSTALL_PREFIX=" + INSTALL_DIR,
        "-DCOMPILE_TESTS=OFF",
        "-DCOMPILE_STUBGEN=OFF",
        "-DCOMPILE_EXAMPLES=OFF",
        "-DHTTP_SERVER=OFF",
        "-DHTTP_CLIENT=ON",
        "-DREDIS_CLIENT=OFF",
        "-DREDIS_SERVER=OFF",
        "-DCPPREST_CLIENT=OFF",
        "-DUNIX_DOMAIN_SOCKET_CLIENT=OFF",
        "-DUNIX_DOMAIN_SOCKET_SERVER=OFF",
        "-DFILE_DESCRIPTOR_CLIENT=OFF",
        "-DFILE_DESCRIPTOR_SERVER=OFF",
        "-DTCP_SOCKET_CLIENT=OFF",
        "-DTCP_SOCKET_SERVER=OFF",
        repo_dir
    ]
    run_command(cmake_cmd, cwd=build_dir, env=env)
    run_command(["make", "-j4"], cwd=build_dir, env=env)
    run_command(["make", "install"], cwd=build_dir, env=env)

def compile_project():
    print("Compiling CryptoClutch...")
    
    # Files to compile
    sources = ["main.cpp", "Crypto.cpp", "bitcoinapi.cpp"]
    objects = []
    
    # Compilation flags
    include_dirs = [
        ".",
        os.path.join(INSTALL_DIR, "include")
    ]
    lib_dirs = [
        os.path.join(INSTALL_DIR, "lib"),
        os.path.join(INSTALL_DIR, "lib64") # Some distros use lib64
    ]
    libs = ["jsoncpp", "jsonrpccpp-client", "jsonrpccpp-common", "curl"]
    
    cxx_flags = ["-std=c++14", "-O3", "-Wall"]
    for d in include_dirs:
        cxx_flags.append(f"-I{d}")
        
    for src in sources:
        obj = src.replace(".cpp", ".o")
        cmd = ["g++"] + cxx_flags + ["-c", src, "-o", obj]
        run_command(cmd)
        objects.append(obj)
    
    # Link
    ld_flags = []
    for d in lib_dirs:
        ld_flags.append(f"-L{d}")
        ld_flags.append(f"-Wl,-rpath,{d}") # For runtime shared lib loading
        
    for lib in libs:
        ld_flags.append(f"-l{lib}")
        
    cmd = ["g++"] + objects + ld_flags + ["-o", "CryptoClutch"]
    run_command(cmd)
    print("Successfully compiled CryptoClutch binary!")

if __name__ == "__main__":
    setup_dirs()
    build_jsoncpp()
    build_libjsonrpccpp()
    compile_project()
