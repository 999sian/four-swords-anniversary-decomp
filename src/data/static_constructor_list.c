/* func_0200c4d0 calls each startup constructor and stops at the null word.
 * The original constructor code labels retain their existing model names. */
typedef void (*StaticConstructor)(void);
extern void data_020df208(void);
extern void data_020df27c(void);
extern void data_020df2f4(void);
extern void data_020df334(void);
extern void data_020df398(void);
extern void data_020df3e0(void);
extern void data_020df458(void);
extern void data_020df470(void);
extern void data_020df510(void);
extern void data_020df524(void);
extern void data_020df53c(void);
extern void data_020df554(void);

StaticConstructor data_020df56c[13] = {
    data_020df208, data_020df27c, data_020df2f4, data_020df334,
    data_020df398, data_020df3e0, data_020df458, data_020df470,
    data_020df510, data_020df524, data_020df53c, data_020df554, 0
};
