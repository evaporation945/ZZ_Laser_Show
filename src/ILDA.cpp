#include "../include/ILDA.h"
ILDA_Header_t header;
File file;
ILDA_Buffer_t ILDA_Buffer;
// unsigned long frameStart;

// ILDAFile *ilda = new ILDAFile();
// static const char *TAGILDA = "ILDA";


ILDAFile::ILDAFile()
{  
  file_frames = 0;
  cur_frame = 0;
}

ILDAFile::~ILDAFile()
{

}

// 打印ILDA文件header信息
void ILDAFile::dump_header(const ILDA_Header_t &header)
{
#ifdef ILDA_DEBUG
    // 调试模式下输出详细信息
    ESP_LOGI("ILDA", "ILDA[%.4s] Fmt:%u", header.ILDA, header.format);
    ESP_LOGI("ILDA", "Frame: %.8s, Company: %.8s", 
             header.frame_name, header.company_name);
    ESP_LOGI("ILDA", "Records: %u, Frame %u/%u", 
             header.records, header.frame_number, header.total_frames);
#else
    // 发布模式下简化输出或完全禁用
    ESP_LOGD("ILDA", "Frame %u: %u records", header.frame_number, header.records);
#endif
}

// 读取ILDA文件header
bool ILDAFile::read(fs::FS &fs, const char *fname)
{
  file = fs.open(fname);
  if (!file)
  {
    return false;
  }
  file.read((uint8_t *)&header, sizeof(ILDA_Header_t));
  header.records = ntohs(header.records);
  header.total_frames = ntohs(header.total_frames);
  // dump_header(header);
  file_frames = header.total_frames;
  frameStart = file.position();
  return true;
}

// // 缓存下一帧的内容
// bool ILDAFile::tickNextFrame()
// {
//   // ESP_LOGI(TAGILDA, "tickNextFrame running on core %d", xPortGetCoreID());

//   // 投影SD卡中的media模式
//   if (DrawNow_Flag == 0)
//   {
//     // 这个buffer内未缓存过数据或者缓存的数据已经被投影出去了，可以缓存新的数据了
//     if (frames[cur_buffer].isBuffered == false)
//     {
//       frames[cur_buffer].number_records = header.records;

//       // frames[cur_buffer].records = (ILDA_Record_t *)malloc(sizeof(ILDA_Record_t) * header.records);

//       // 缓存records并进行字节序转化
//       ILDA_Record_t *records = frames[cur_buffer].records;
//       for (int i = 0; i < header.records; i++)
//       {
//         file.read((uint8_t *)(records + i), sizeof(ILDA_Record_t));
//         records[i].x = ntohs(records[i].x);
//         records[i].y = ntohs(records[i].y);
//         records[i].z = ntohs(records[i].z);
//       }

//       // 读取下一帧的header
//       file.read((uint8_t *)&header, sizeof(ILDA_Header_t));
//       header.records = ntohs(header.records);
//       header.total_frames = ntohs(header.total_frames);

//       frames[cur_buffer].isBuffered = true; // 缓存成功，把这一帧标记为buffered

//       // 只设置了三帧的buffer，轮流缓存数据帧
//       cur_buffer++;
//       if (cur_buffer > bufferFrames - 1)
//       {
//         cur_buffer = 0;
//       }
//       // 此文件播放完毕，继续循环播放
//       cur_frame++;
//       if (cur_frame > file_frames - 1)
//       {
//         cur_frame = 0;
//         // 自动播放
//         if (AutoPlay_Flag == 1)
//         {
//           nextMedia(1);
//         }
//         else
//           nextMedia(0);
//       }
//       return true;
//     }
//     else
//     // 全部都缓存了
//     {
//       return false;
//     }
//   }
//   // DrawNow模式，暂时只开发到一帧
//   else
//     { 
//     // ESP_LOGI(TAGILDA, "DrawNow mode, tick a record!");

//     // 激光状态标记位，保证画迹断开后的第一个点不亮，防止曲线自动封闭
//     // ESP_LOGI(TAGILDA, "DrawNow mode, tick a record!, X_Position: %d, Y_Position: %d, X_Position_Old: %d, Y_Position_Old: %d", X_Position, Y_Position, X_Position_Old, Y_Position_Old);
//     if (abs(X_Position_Old - X_Position) > 20 || abs(Y_Position_Old - Y_Position) > 20)
//     {
//       ilda->frames[0].records[DrawNow_records_position].status_code = 0b01000000; // 不亮的状态码
//     }
//     else
//     {
//       ilda->frames[0].records[DrawNow_records_position].status_code = 0b00000000;
//     }
//     X_Position_Old = X_Position;
//     Y_Position_Old = Y_Position;

//     // 色轮颜色信息处理，将颜色信息存到用8位的color中
//     ilda->frames[0].records[DrawNow_records_position].color = 0;
//     lv_color_t color = lv_colorwheel_get_rgb(ui_Colorwheel1);
//     if (LV_COLOR_GET_R(color) > 15)
//     {
//       ilda->frames[0].records[DrawNow_records_position].color |= 0b11100000;
//     }

//     if (LV_COLOR_GET_G(color) > 31)
//     {
//       ilda->frames[0].records[DrawNow_records_position].color |= 0b00011000;
//     }

//     if (LV_COLOR_GET_B(color) > 15)
//     {
//       ilda->frames[0].records[DrawNow_records_position].color |= 0b00000111;
//     }

//     ilda->frames[0].records[DrawNow_records_position].x = X_Position;
//     ilda->frames[0].records[DrawNow_records_position].y = Y_Position;

//     // ESP_LOGI(TAGILDA, "DrawNow mode, tick a record! x: %d, y: %d, color: %d, status_code: %d", X_Position, Y_Position, ilda->frames[0].records[DrawNow_records_position].color, ilda->frames[0].records[DrawNow_records_position].status_code);

//     DrawNow_records_position++;
//     ilda->frames[0].number_records++;

//     return false; // 存完这个点就让fileBufferLoop阻塞
//   }
// }