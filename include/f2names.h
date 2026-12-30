#ifndef F2NAMES_H
#define F2NAMES_H
/* What only File 2 has, for the parts of File 1's C that are for File 2: F2_func_X and F2_D_X are its own addresses (tools/build.py, tools/f2use.py). */
#ifdef VERSION_F2
extern s32 F2_D_0024AC1C;
extern u32 **F2_D_0021ECA0[];
extern char ***F2_D_0021EC60[];
void F2_func_001AC0E0(void);
void F2_func_001A9030(s32 install);
void F2_func_001CC130(void);
void F2_func_001AEFE0(s32 a);
void F2_func_001AE830(void);
void F2_func_001AC0C0(void);
#endif
#endif
