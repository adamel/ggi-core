#ifndef _color_magic_h_
#define _color_magic_h_

#if GGI_COLOR_PRECISION == 16
# define MAGIC_1	0xffff
# define MAGIC_2	0x5555
# define MAGIC_3	0x2492
# define MAGIC_4	0x1111
# define MAGIC_5	0x0842
# define MAGIC_6	0x0410
# define MAGIC_7	0x0204
# define MAGIC_8	0x0101
# define MAGIC_9	0x0080
# define MAGIC_10	0x0040
# define MAGIC_11	0x0020
# define MAGIC_12	0x0010
# define MAGIC_13	0x0008
# define MAGIC_14	0x0004
# define MAGIC_15	0x0002
#endif

#ifndef MAGIC_1
#  error GGI_COLOR_PRECISION is unknown!
#endif

#endif /* _color_magic_h_ */
