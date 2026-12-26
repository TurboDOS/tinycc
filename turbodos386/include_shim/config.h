/* TurboDOS 32-bit (.386) configuration for TinyCC */
#ifndef _TCC_TURBODOS_CONFIG_H
#define _TCC_TURBODOS_CONFIG_H

#define TCC_VERSION "0.9.28rc"
#define TCC_TARGET_I386 1
#define ONE_SOURCE 1
#define CONFIG_TCC_STATIC 1
#define CONFIG_TCC_SEMLOCK 0
#define CONFIG_TCC_BACKTRACE 0
#define CONFIG_TCC_BCHECK 0
#define CONFIG_TCC_PREDEFS 0

#ifndef CONFIG_TCCDIR
#define CONFIG_TCCDIR "A:\\INC"
#endif

#endif
