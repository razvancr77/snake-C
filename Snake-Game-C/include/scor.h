#ifndef SCOR_H
#define SCOR_H

int initializare_scorRecord(const char *filename);
int read_score(const char *filename);
int update_score(const char *filename,int new_record);
int trebuieInitializat(const char *filename);
#endif
