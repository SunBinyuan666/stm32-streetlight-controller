/***********************************************************************************
 * @file      lumen_port.h
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     Lumen UI 移植层接口(SSD1315 I2C1 + 三键), 启动后不返回
 *
 * @history   V1.3.0 首版: 适配本板 I2C1/PB6-PB7 与 KEY1-3          ---2026-12-16
 **********************************************************************************/
#ifndef __LUMEN_PORT_H
#define __LUMEN_PORT_H

/* 启动 Lumen UI 事件循环(内部 OLED 探测失败也照常运行), 永不返回 */
void lumen_run(void) __attribute__((noreturn));

#endif
