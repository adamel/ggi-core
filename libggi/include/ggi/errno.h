/*
 * LibGGI error definitions.
 *
 * Written 1998 by Andreas Beck <becka@ggi-project.org>
 *
 * LibGGI returncode policiy is usually (unless otherwise noted):
 *
 * ==0 on normal completion
 *  >0 when giving additional hints or returning nonnegative integer data
 *  <0 for errors
 *
 * GGI error codes are of the form GGI_E*, and are guaranteed to be 
 * negative (except GGI_EOK of course).
 */

#define GGI_EOK		  0	/* All is well */
#define GGI_EPERM	 -1	/* Operation not permitted */
#define GGI_ENOENT	 -2	/* No such file or directory */
#define GGI_EINTR	 -4	/* Interrupted system call */
#define GGI_EIO		 -5	/* I/O error */
#define GGI_ENXIO	 -6	/* No such device or address */
#define GGI_EBADF	 -9	/* Bad file number or struct reference */
#define GGI_EAGAIN	-11	/* Try again */
#define GGI_ENOMEM	-12	/* Out of memory */
#define GGI_EACCES	-13	/* Permission denied */
#define GGI_EBUSY	-16	/* Device or resource busy */
#define GGI_EEXIST	-17	/* Ressource exists */
#define GGI_ENODEV	-19	/* No such device */
#define GGI_EINVAL	-22	/* Invalid argument */
#define GGI_EDEADLK	-35	/* Deadlock would occur */
#define GGI_ERESTART	-85	/* Interrupted call should be restarted */
