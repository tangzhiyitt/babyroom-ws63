/*
 * 婴儿房看护 —— 板载热点（新增）
 * 作用：板子一边连随身WiFi上云（STA），一边自己开一个热点，热点名用自己名字，
 *       验收时同学/老师搜 WiFi 列表就能认出是谁的板子。
 * 代码来自你之前验证过能跑通的 softap_sample.c（SSID=tangzhiyi、WPA2、信道6）。
 */
#ifndef BABYROOM_AP_H
#define BABYROOM_AP_H

/* 启动板载热点，返回 0 成功 */
int babyroom_softap_start(void);

#endif /* BABYROOM_AP_H */
