#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER   "src/"

int main(int argc, char** argv)
{
  NOB_GO_REBUILD_URSELF(argc, argv);

  if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

  Nob_Cmd cmd = {0};

  const char *home = getenv("HOME");
  if (home) printf("HOME = %s\n", home);

  Nob_String_Builder include_dirs = {0};
  nob_sb_append_cstr(&include_dirs, "-I");
  nob_sb_append_cstr(&include_dirs, home);
  nob_sb_append_cstr(&include_dirs, "/opt/include");
  nob_sb_append_null(&include_dirs);

  Nob_String_Builder lib_dirs = {0};
  nob_sb_append_cstr(&lib_dirs, "-L");
  nob_sb_append_cstr(&lib_dirs, home);
  nob_sb_append_cstr(&lib_dirs, "/opt/lib");
  nob_sb_append_null(&lib_dirs);

  nob_cmd_append(&cmd, 
                "cc", 
                  SRC_FOLDER"main.c",
                  "-Wall",
                  "-Wextra",
                  include_dirs.items,
                  "-lraylib",
                  "-lm",
                  lib_dirs.items,
                  "-o", BUILD_FOLDER"game", 
                 );

  if (!nob_cmd_run(&cmd)) return 1;

  nob_sb_free(include_dirs);
  nob_sb_free(lib_dirs);

  return 0;
}
