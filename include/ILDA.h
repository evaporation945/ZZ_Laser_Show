#ifndef H_ILDAFILE_H
#define H_ILDAFILE_H
#include <stdint.h> 
#include <FS.h>
#include "main.h"

#define buffer_frames_num 5 // ILDA缓存帧数
#define MAX_RECORDS 1000  //固定每帧最大点数，超出部分会被拆分为下一帧

typedef struct
{
    char ILDA[4];
    uint8_t reserved1[3];
    uint8_t format;
    char frame_name[8];
    char company_name[8];
    volatile uint16_t records;
    uint16_t frame_number;
    uint16_t total_frames;
    uint8_t projector_number;
    uint8_t reserved2;
} ILDA_Header_t;

typedef struct
{
    volatile int16_t x;
    volatile int16_t y;
    volatile int16_t z;
    volatile uint8_t status_code;
    volatile uint8_t color;
} ILDA_Record_t;

typedef struct
{
    ILDA_Record_t records[MAX_RECORDS];
    uint16_t number_records;
    bool isBuffered = false;
} ILDA_Frame_t;

typedef struct 
{
    ILDA_Frame_t frames[buffer_frames_num];
    volatile int8_t buffer_head = 0;
    volatile int8_t buffer_tail = 0;
    volatile int8_t buffer_count= 0;
    volatile int8_t Cur_point_num = 0;    //缓存帧的点数
    volatile int8_t Cur_point_location = 0;  //缓存振的目前缓存到的位数
    volatile bool Cur_ILDA_End = false;
} ILDA_Buffer_t;


class ILDAFile
{
private:
    void dump_header(const ILDA_Header_t &header);

public:
    ILDAFile();
    ~ILDAFile();
    bool open_file(const char *fname);
    bool close_file();
    bool read_head();
    bool data_buffer();
    bool tickNextFrame();
    volatile int file_frames;
    volatile int cur_frame;
};


extern FILE *file;
extern ILDA_Buffer_t ILDA_Buffer;
extern ILDA_Header_t header_cur;

#endif /* H_ILDAFILE_H */