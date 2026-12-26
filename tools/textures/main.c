/*
 * bo4-textures: Burnout Revenge's textures made larger ahead of playing (the toolkit's
 * tools/texture_upscale/prebuild.h). They are in its .txd, .bin, .bgv and .btv files,
 * enviro.dat and static.dat, uncompressed.
 */
#include "prebuild.h"

int main(void)
{
    static const char *const skip[] = { ".xmv", ".xwb", ".rws", ".awd", ".xbe", NULL };
    static const uint64_t leave[] = {
        /* A track's sky, two columns of colours: larger, some horizons slope. */
        0xff26add109c2d3ae, 0x094b82a97fd1bf90, 0x66387309024bba15, 0xc530a484781bdd92,
        0xcb4cababb60359b5, 0x58e888414d25c1fe, 0xf23659db0c8adb29, 0x5f3caf6e2a550530,
        0x87126151a4ccc24c, 0x76d326d6ef093f63, 0xe708feb3180be90e, 0xe0250a1c72e8bd54,
        0x58b283bdcdcc419e, 0x62164b7562cf0c0c, 0x76c40ee9394f3f2b, 0xcc9c210b6eb17416,
        0
    };

    return prebuild_main("Burnout Revenge", skip, leave, prebuild_resources);
}
