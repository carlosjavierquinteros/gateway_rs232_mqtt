#pragma once
// Stubs para driver RS232 (MAX3232) - implementar más adelante
void rs232_init(void);
int rs232_read_line(char *buf, int buf_len);
void rs232_write(const char *buf);
