#ifndef H_ILDAFILE_H
#define H_ILDAFILE_H
#include <stdint.h> 
#include <FS.h>
// header是静态读取的，record是动态读取的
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
    ILDA_Record_t *records;
    uint16_t number_records;
    bool isBuffered = false;
} ILDA_Frame_t;

class ILDAFile
{
private:
    void dump_header(const ILDA_Header_t &header);

public:
    ILDAFile();
    ~ILDAFile();
    bool read(fs::FS &fs, const char *fname);
    bool tickNextFrame();
    ILDA_Frame_t *frames;
    volatile int file_frames;
    volatile int cur_frame;
    volatile int cur_buffer;
};

#endif /* H_ILDAFILE_H */