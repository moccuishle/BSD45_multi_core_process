/*
 * kern_clock.c - split out of kernel/sys/usermode.c (S534).
 * 由 usermode.c 按 4.5BSD 模块拆分，逻辑与拆分前逐行等价。
 */
#include <sys/um_private.h>

/* static forward declarations (same file only) */
static int rtc_bcd(int v);
static long rtc_days(int y, int m, int d);


/* 中文：把 CMOS RTC 的 BCD 编码字节 v 转换为十进制整数 */
/* EN: Convert a BCD-encoded CMOS RTC byte v into a decimal integer */
static int
rtc_bcd(int v)
{

	return ((v & 0xf) + (v >> 4) * 10);
}


/* 中文：把年月日 (y,m,d) 换算为自 1970-01-01 起的天数，考虑闰年 */
/* EN: Convert a date (y,m,d) into days since 1970-01-01, accounting for leap years */
static long
rtc_days(int y, int m, int d)
{
	static const int mdays[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243,
	    273, 304, 334 };
	long days = 0;
	int i, leap;

	for (i = 1970; i < y; i++) {
		leap = (i % 4 == 0 && (i % 100 != 0 || i % 400 == 0));
		days += 365 + leap;
	}
	days += mdays[m - 1];
	if (m > 2 && (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)))
		days++;
	days += d - 1;
	return (days);
}


/* 中文：直接从 CMOS RTC 读取当前时间并换算为 Unix 纪元秒数，处理 12/24 小时与 BCD/二进制格式，非法日期返回 0 */
/* EN: Read the current time directly from the CMOS RTC and convert to Unix epoch seconds,
 * handling 12/24-hour and BCD/binary formats; invalid dates return 0
 */
long
rtc_epoch(void)
{
	int sec, min, hour, day, mon, year, i;
	unsigned char sb;

	/* wait for the update-in-progress flag to clear */
	for (i = 0; i < 1000000; i++)
		if ((rtcin(0x0a) & 0x80) == 0)
			break;
	sb = rtcin(0x0b);
	sec = rtcin(0x00);
	min = rtcin(0x02);
	hour = rtcin(0x04);
	day = rtcin(0x07);
	mon = rtcin(0x08);
	year = rtcin(0x09);
	if ((sb & 0x02) == 0 && (hour & 0x80) != 0)	/* 12-hour clock, PM */
		hour = (hour & 0x7f) + 12;
	if ((sb & 0x04) == 0) {				/* BCD, not binary */
		sec = rtc_bcd(sec);
		min = rtc_bcd(min);
		hour = rtc_bcd(hour);
		day = rtc_bcd(day);
		mon = rtc_bcd(mon);
		year = rtc_bcd(year);
	}
	if (mon < 1 || mon > 12 || day < 1 || day > 31)
		return (0);
	return (rtc_days(year + 2000, mon, day) * 86400L +
	    hour * 3600L + min * 60L + sec);
}
