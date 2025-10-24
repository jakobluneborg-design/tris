#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
struct vec2 {
	int x;
	int y;
};
typedef struct vec2 vec2;
void disp_out(int disp[],vec2 disp_s){
	system("clear");
	for(int row_i=0;row_i<disp_s.y;row_i++){
		int row=disp[row_i];
		printf("%d\t|",row_i);
		for(int bin_i=disp_s.x-1;bin_i>=0;bin_i--){
			int bin=(1<<bin_i)&row;
			if(bin>0){
				printf("#");
			}else{
				printf(" ");
			}
		}
		printf("|\t%d\n",row);
	}
}
struct tmino {
	vec2 pos;
	vec2 cell[4];
};
typedef struct tmino tmino;
tmino rand_tmino(vec2 s_pos){
	tmino n_tmino;
	n_tmino.pos=s_pos;
	switch(rand()%2){//NOTE: ALWAYS LEAVE THE NUMBER ONE OVER THE MAX CASE
		case 0: //LINE
			printf("[SEL LINE]\n");
			n_tmino.cell[0].x=-1;
			n_tmino.cell[0].y=0;
			n_tmino.cell[1].x=0;
			n_tmino.cell[1].y=0;
			n_tmino.cell[2].x=1;
			n_tmino.cell[2].y=0;
			n_tmino.cell[3].x=2;
			n_tmino.cell[3].y=0;
			break;
		case 1: //BLOCK
			printf("[SEL BLOCK]\n");
			n_tmino.cell[0].x=0;
			n_tmino.cell[0].y=0;
			n_tmino.cell[1].x=1;
			n_tmino.cell[1].y=0;
			n_tmino.cell[2].x=0;
			n_tmino.cell[2].y=1;
			n_tmino.cell[3].x=1;
			n_tmino.cell[3].y=1;
			break;
		default:
			printf("<!CASE DEFAULTED!>\n");
	}
	return n_tmino;
}
int* ins_tmino(int disp[],vec2 disp_s,tmino t_tmino){
	for(int cell_i=0;cell_i<4;cell_i++){
		int row_i=t_tmino.pos.y+t_tmino.cell[cell_i].y;
		int row=disp[row_i];
		int abs_x=t_tmino.pos.x+t_tmino.cell[cell_i].x;
		printf("[posinfo]: x(%d, %d), y(%d, %d)\n",t_tmino.pos.x,t_tmino.cell[cell_i].x,t_tmino.pos.y,t_tmino.cell[cell_i].y);
		if(abs_x>disp_s.x||abs_x<0){//OUT OF BOUNDS
			printf("<!OOB ERR!>:\n%d, %d;\n",abs_x,disp_s.x);
			disp[0]=-1;//OOB CODE
			return disp;
		}
		int bin_i=disp_s.x-abs_x-1;
		int bin=1<<bin_i;
		printf("[bin]: %d\n",bin);
		int n_bin=disp[row_i]^bin;
		if(n_bin==0){//COLLISION
			printf("[COLLISION]\n");
			disp[0]=-2;//COLLISION CODE
			return disp;
		}
		disp[row_i]=n_bin;
	}
	return disp;
}
int main() {
	srand(time(NULL));
	vec2 disp_s;
	disp_s.x = 8;
	disp_s.y = 10;
	int disp[disp_s.y];
	for(int i=0;i<disp_s.y;i++){
		disp[i]=0;
	}
	while(true){
		vec2 n_pos={2,1};
		tmino c_tmino=rand_tmino(n_pos);
		int t_tmino=true;
		while(true){
			sleep(1);
			int* n_disp=ins_tmino(disp,disp_s,c_tmino);
			if(n_disp[0]=-1){
				continue;
			}else if(n_disp[0]=-2){
				break;
			}
			disp_out(n_disp,disp_s);
			c_tmino.pos.y++;
	}
}
