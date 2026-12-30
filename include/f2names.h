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
/* main/f2text.c: the texts in the console's language */
char *F2_func_001C1610(s32 i);
char *F2_func_001C16E0(s32 i);
char *F2_func_001C1710(s32 i);
char *F2_func_001C1740(s32 i);
char *F2_func_001C1770(s32 i);
char *F2_func_001C17A0(s32 i);
char *F2_func_001C17D0(s32 i);
char *F2_func_001C18A0(s32 i);
char *F2_func_001C19B0(s32 i);
char *F2_func_001C1A10(s32 i);
char *F2_func_001C1A40(s32 i);
char *F2_func_001C1A70(s32 i);
char *F2_func_001C1AA0(s32 i);
char *F2_func_001C1EC0(s32 i);
char *F2_func_001C1EF0(s32 i);
char *F2_func_001C1F40(s32 i);
char **F2_func_001C1BC0(void);
char **F2_func_001C1BE0(void);
char **F2_func_001C1C00(void);
char **F2_func_001C1C20(void);
char **F2_func_001C1C40(void);
char **F2_func_001C1C60(void);
char **F2_func_001C1C80(void);
char **F2_func_001C1CA0(void);
char **F2_func_001C1CC0(void);
char **F2_func_001C1CE0(void);
char **F2_func_001C1D00(void);
char **F2_func_001C1D20(void);
char **F2_func_001C1D40(void);
char **F2_func_001C1D60(void);
char **F2_func_001C1D80(void);
char **F2_func_001C1DA0(void);
char **F2_func_001C1DC0(void);
char **F2_func_001C1DE0(void);
char **F2_func_001C1E00(void);
char **F2_func_001C1E20(void);
char **F2_func_001C1E40(void);
char **F2_func_001C1E60(void);
char **F2_func_001C1E80(void);
char **F2_func_001C1EA0(void);
char *F2_func_001C1800(s32 n);
char *F2_func_001C18D0(s32 who, s32 costume);
char *F2_func_001C1B70(s32 n);
char **F2_func_001C1F20(void);
#endif
#endif
