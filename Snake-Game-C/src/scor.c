#include<stdio.h>
#include<stdlib.h>

int initializare_scorRecord(const char *filename)
{
  FILE *f=fopen(filename,"wb");
  if(f==NULL)
    {
      fprintf(stderr,"Nu s-a putut initializa fisierul de scor\n");
      return -1;
    }
  int scor=0;
  if(fwrite(&scor,sizeof(int),1,f) != 1)
    {
      fprintf(stderr,"Nu s-a putut initializa fisierul de scor cu 0\n");
      fclose(f);
      return -1;
    }
  fclose(f);
  return 0;
}

int read_score(const char *filename)
{
  int scor=-1;
  FILE *f=fopen(filename,"rb");
  if(f==NULL)
    {
      fprintf(stderr,"Nu s-a putut deschide fisierul de scor pentru citire\n");
      return scor;
    }
  if(fread(&scor,sizeof(int),1,f) != 1)
    {
      fprintf(stderr,"Nu s-a putut citi din  fisierul de scor\n");
      fclose(f);
      return scor;
    }
  fclose(f);
  return scor;
}


int update_score(const char *filename,int new_record)
{
  FILE *f=fopen(filename,"wb");
  if(f==NULL)
    {
      fprintf(stderr,"Nu s-a putut deschide fisierul de scor pentru update\n");
      return -1;
    }
  if(fwrite(&new_record,sizeof(int),1,f) != 1)
    {
      fprintf(stderr,"Nu s-a putut actualiza fisierul de scor\n");
      fclose(f);
      return -1;
    }
  fclose(f);
  return 0;
}

int trebuieInitializat(const char *filename)
{
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        // Fișierul nu există sau nu poate fi deschis => trebuie inițializat
        return -1;
    }

    int scor;
    int n = fread(&scor, sizeof(int), 1, f);
    fclose(f);

    if (n != 1)
      {
        // Fișierul este corupt sau incomplet => trebuie inițializat
        return -1;
      }
    return 0;
}
