
/*
 * ps5-ip-browser
 *
 * Opens the PS5's built-in web browser at a predefined URL.
 * Optionally, it also installs a tile in the "Media" section
 * of the PS5 home screen. Selecting this tile launches the browser
 * and navigates directly to the configured URL.
 *
 * Build-time configuration (see Makefile):
 *   TARGET_URL      Full destination URL, e.g. "http://YOUR_SERVER_IP:8080/"
 *   INSTALL_TILE    1 = install/update the home screen tile, 0 = disabled
 *   UNINSTALL_ONLY  1 = only uninstall the tile and exit
 *   TITLE_ID        Tile title ID, e.g. "IPBR00001"
 */

#include <errno.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef TARGET_URL
#define TARGET_URL "http://YOUR_SERVER_IP/"
#endif
#ifndef TITLE_ID
#define TITLE_ID "IPBR00001"
#endif
#ifndef INSTALL_TILE
#define INSTALL_TILE 1
#endif
#ifndef UNINSTALL_ONLY
#define UNINSTALL_ONLY 0
#endif

/* ---- System function declarations (stubs provided by ps5-payload-sdk) ---- */
int sceUserServiceInitialize(void *);
int sceUserServiceTerminate(void);
int sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

int sceAppInstUtilInitialize(void);
int sceAppInstUtilTerminate(void);
int sceAppInstUtilAppInstallTitleDir(const char *title_id, const char *dir,
                                     void *reserved);
int sceAppInstUtilAppUnInstall(const char *title_id);

typedef struct {
  char reserved[45];
  char message[3075];
} notify_req_t;
int sceKernelSendNotificationRequest(int, notify_req_t *, size_t, int);

/* ---- param.json and icon0.png are embedded into the payload at build time ---- */
#if INSTALL_TILE && !UNINSTALL_ONLY
#define EMBED(sym, path)                                                       \
__asm__(".section .rodata\n"                                                 \
".balign 16\n"                                                       \
".global " #sym "\n" #sym ":\n"                                      \
".incbin \"" path "\"\n"                                             \
".global " #sym "_end\n" #sym "_end:\n"                              \
".previous\n");                                                      \
extern const uint8_t sym[];                                                  \
extern const uint8_t sym##_end[];

EMBED(param_json, PARAM_JSON_PATH)
EMBED(icon0_png, ICON_PNG_PATH)
#endif

/* ------------------------------------------------------------------------- */

static void notify(const char *fmt, ...) {
  notify_req_t req;
  va_list ap;

  memset(&req, 0, sizeof(req));
  va_start(ap, fmt);
  vsnprintf(req.message, sizeof(req.message), fmt, ap);
  va_end(ap);

  printf("[ip-browser] %s\n", req.message);
  sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
}

#if INSTALL_TILE && !UNINSTALL_ONLY
static int write_file(const char *path, const uint8_t *data, size_t len) {
  FILE *f = fopen(path, "wb");
  if (!f) {
    return -1;
  }
  size_t n = fwrite(data, 1, len, f);
  fclose(f);
  return n == len ? 0 : -1;
}

/* Returns 1 if the file is missing or differs from the expected content. */
static int differs(const char *path, const uint8_t *data, size_t len) {
  struct stat st;
  if (stat(path, &st) || (size_t)st.st_size != len) {
    return 1;
  }
  FILE *f = fopen(path, "rb");
  if (!f) {
    return 1;
  }
  int diff = 0;
  uint8_t buf[4096];
  size_t off = 0, n;
  while (!diff && (n = fread(buf, 1, sizeof(buf), f)) > 0) {
    if (off + n > len || memcmp(buf, data + off, n)) {
      diff = 1;
    }
    off += n;
  }
  fclose(f);
  return diff || off != len;
}

static int install_tile(void) {
  const char *app_dir = "/user/app/" TITLE_ID;
  const char *sys_dir = "/user/app/" TITLE_ID "/sce_sys";
  const char *param_path = "/user/app/" TITLE_ID "/sce_sys/param.json";
  const char *icon_path = "/user/app/" TITLE_ID "/sce_sys/icon0.png";
  size_t param_len = (size_t)(param_json_end - param_json);
  size_t icon_len = (size_t)(icon0_png_end - icon0_png);

  if (!differs(param_path, param_json, param_len) &&
    !differs(icon_path, icon0_png, icon_len)) {
    printf("[ip-browser] Tile is already up to date\n");
  return 0;
    }

    int err = sceAppInstUtilInitialize();
    if (err) {
      notify("IP Browser: AppInstUtil initialization failed (0x%08X)", err);
      return -1;
    }

    if ((mkdir(app_dir, 0755) && errno != EEXIST) ||
      (mkdir(sys_dir, 0755) && errno != EEXIST)) {
      notify("IP Browser: Failed to create %s (errno %d)", sys_dir, errno);
    sceAppInstUtilTerminate();
    return -1;
      }

      if (write_file(param_path, param_json, param_len) ||
        write_file(icon_path, icon0_png, icon_len)) {
        notify("IP Browser: Failed to write files to %s", sys_dir);
      sceAppInstUtilTerminate();
      return -1;
        }

        err = sceAppInstUtilAppInstallTitleDir(TITLE_ID, "/user/app/", 0);
        sceAppInstUtilTerminate();
        if (err) {
          notify("IP Browser: Registration failed (0x%08X)", err);
          return -1;
        }

        notify("IP Browser tile installed (Media tab)");
        return 0;
}
#endif

#if UNINSTALL_ONLY
static int uninstall_tile(void) {
  int err = sceAppInstUtilInitialize();
  if (err) {
    notify("IP Browser: AppInstUtil initialization failed (0x%08X)", err);
    return -1;
  }
  err = sceAppInstUtilAppUnInstall(TITLE_ID);
  sceAppInstUtilTerminate();
  if (err) {
    notify("IP Browser: Uninstallation failed (0x%08X)", err);
    return -1;
  }
  notify("IP Browser tile removed");
  return 0;
}
#endif

int main(void) {
  int prio = 256;
  int rc = EXIT_SUCCESS;

  if (sceUserServiceInitialize(&prio)) {
    perror("sceUserServiceInitialize");
  }

  #if UNINSTALL_ONLY
  if (uninstall_tile()) {
    rc = EXIT_FAILURE;
  }
  #else
  #if INSTALL_TILE
  install_tile(); /* Non-fatal: the browser can still open without the tile. */
  #endif
  int err = sceSystemServiceLaunchWebBrowser(TARGET_URL, NULL);
  if (err) {
    notify("IP Browser: Failed to launch browser (0x%08X)", err);
    rc = EXIT_FAILURE;
  } else {
    printf("[ip-browser] Browser opened at %s\n", TARGET_URL);
  }
  #endif

  sceUserServiceTerminate();
  return rc;
}
