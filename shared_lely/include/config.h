#ifndef LELY_BARE_METAL_CONFIG_H_
#define LELY_BARE_METAL_CONFIG_H_

/* Use Newlib standard malloc/realloc/free when passing NULL to Lely */
/* #define LELY_NO_MALLOC   1 */

#define LELY_NO_STDIO       1
#define LELY_NO_THREADS     1
#define LELY_NO_CXX         1
#define LELY_NO_DAEMON      1
#define LELY_NO_DIAG        1
#define LELY_NO_ERRNO       1
#define LELY_NO_CANFD       1

/* Disable unused high-level master/file services for lean MCU footprint */
#define LELY_NO_CO_DCF      1
#define LELY_NO_CO_CSDO     1
#define LELY_NO_CO_GW       1
#define LELY_NO_CO_GW_TXT   1
#define LELY_NO_CO_LSS      1
#define LELY_NO_CO_MASTER   1
#define LELY_NO_CO_NG       1
#define LELY_NO_CO_NMT_BOOT 1
#define LELY_NO_CO_NMT_CFG  1
#define LELY_NO_CO_SYNC     1
#define LELY_NO_CO_TIME     1
#define LELY_NO_CO_WTM      1

#endif /* LELY_BARE_METAL_CONFIG_H_ */

