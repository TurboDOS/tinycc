#ifndef _TIME_H
#define _TIME_H
typedef long time_t;
struct tm {
    int tm_sec, tm_min, tm_hour;
    int tm_mday, tm_mon, tm_year;
    int tm_wday, tm_yday, tm_isdst;
};
time_t time(time_t *tloc);
struct tm *localtime(const time_t *timep);
#endif
