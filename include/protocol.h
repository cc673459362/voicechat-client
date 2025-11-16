#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>

// 定义数据包类型
enum PacketType {
    JOIN_ROOM = 1,
    LEAVE_ROOM,
    VOICE_DATA
};

// 房间加入数据包结构
struct JoinRoomPacket {
    uint32_t room_id; // 房间ID
    uint32_t user_id; // 用户ID
};

// 语音数据包结构
struct VoiceDataPacket {
    uint32_t user_id; // 发送者用户ID
    uint32_t data_length; // 数据长度
    char data[]; // 语音数据
};

// 控制数据包结构
struct VoiceChatPacket {
    union {
        uint8_t header;  // 整个头部字节
        struct {
            uint8_t type : 7;  // 7bit类型
            uint8_t c    : 1;  // 1bit标识符
        } bits;
    };
    char data[]; // 数据部分
};

#endif // PROTOCOL_H