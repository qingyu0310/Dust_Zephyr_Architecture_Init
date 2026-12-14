/**
 * @file Irq_handlers.h
 * @author qingyu
 * @brief CAN 接收分发——注册表
 * @version 0.2
 * @date 2026-12-14
 */

#pragma once

#include <cstdint>
#include <zephyr/toolchain.h>   // _CONCAT：宏内拼接 __COUNTER__ 需要两层展开

/**
 * @brief CAN 帧接收回调类型
 */
using CanRxHandler = void (*)(uint8_t* data);

/**
 * @brief CAN 接收条目
 */
struct CanRxEntry
{
    uint16_t     id;
    CanRxHandler handler;
};

// 两级字符串化：先展开宏参数，再转字符串
#define _CAN_RX_STR(x)      #x
#define _CAN_RX_STR2(x)     _CAN_RX_STR(x)

/**
 * @brief 注册 CAN ID 对应的接收处理器（编译期，链接段收集）
 *
 * @param bus_     总线编号（由用户区自行定义并管理对应 .can_rx<bus_> 段遍历）
 * @param id_      CAN ID
 * @param handler_ 回调函数
 */
#define CAN_RX_HANDLER(bus_, id_, handler_)                                         \
    static const CanRxEntry _CONCAT(kCanRxEntry_, __COUNTER__)                      \
    __attribute__((used, __section__(".can_rx"                                      \
        _CAN_RX_STR2(bus_)))) = { id_, handler_ }
