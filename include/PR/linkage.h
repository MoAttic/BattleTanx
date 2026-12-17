#ifndef PR_LINKAGE_H
#define PR_LINKAGE_H

#ifdef _LANGUAGE_C_PLUS_PLUS
#define PR_BEGIN_DECLS extern "C" {
#define PR_END_DECLS }
#else
#define PR_BEGIN_DECLS
#define PR_END_DECLS
#endif

#endif
