#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

typedef struct {
	char tip[3];
	int width, height;
	int x1, x2, y1, y2;
	unsigned char **v;//valorile pt alb-negru
	char alb[50];
	unsigned char **R, **G, **B;//valorile pt cele colorate
} imagine;

int is_number(const char *str)
{
	int i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i] != '\0') {
		if (!isdigit(str[i]))
			return 0; // Nu este numar
		i++;
	}
	return 1; // Este numar
}

void incarcare_imagine(const char *filename, imagine *img, int *selectat)
{
	FILE *in = fopen(filename, "r");
	if (!in) {
		printf("Failed to load %s\n", filename);
		return;
	}
	fgets(img->tip, sizeof(img->tip), in);
	fscanf(in, "%d", &img->width);
	fscanf(in, "%d", &img->height);
	fgets(img->alb, 50, in);
	fgets(img->alb, 50, in);
	if (img->tip[1] == '3' || img->tip[1] == '6') {
		img->R = malloc(img->height * sizeof(unsigned char *));
		img->G = malloc(img->height * sizeof(unsigned char *));
		img->B = malloc(img->height * sizeof(unsigned char *));
		for (int i = 0; i < img->height; i++) {
			img->R[i] = malloc(img->width * sizeof(unsigned char));
			img->G[i] = malloc(img->width * sizeof(unsigned char));
			img->B[i] = malloc(img->width * sizeof(unsigned char));
		}
		for (int i = 0; i < img->height; i++)
			for (int j = 0; j < img->width; j++)
				if (img->tip[1] == '3') {
					fscanf(in, "%hhu", &img->R[i][j]);
					fscanf(in, "%hhu", &img->G[i][j]);
					fscanf(in, "%hhu", &img->B[i][j]);
				} else if (img->tip[1] == '6') {
					fread(&img->R[i][j], sizeof(unsigned char), 1, in);
					fread(&img->G[i][j], sizeof(unsigned char), 1, in);
					fread(&img->B[i][j], sizeof(unsigned char), 1, in);
				}
	} else {
		img->v = malloc(img->height * sizeof(unsigned char *));
		for (int i = 0; i < img->height; i++)
			img->v[i] = malloc(img->width * sizeof(unsigned char));
		for (int i = 0; i < img->height; i++) {
			for (int j = 0; j < img->width; j++)
				if (img->tip[1] == '2')
					fscanf(in, "%hhd", &img->v[i][j]);
				else if (img->tip[1] == '5')
					fread(&img->v[i][j], sizeof(unsigned char), 1, in);
		}
	}
	*selectat = 1;
	img->x1 = 0;
	img->x2 = img->width;
	img->y1 = 0;
	img->y2 = img->height;
	printf("Loaded %s\n", filename);
	fclose(in);
}

void selectare_totala(imagine *img)
{
	img->x1 = 0;
	img->y1 = 0;
	img->x2 = img->width;
	img->y2 = img->height;
	printf("Selected ALL\n");
}

void selectare(imagine *img, char *token, int *selectat)
{
	int x1, x2, y1, y2;
	token = strtok(NULL, " \t\n");
	if (strcmp(token, "ALL") != 0) {
		if (token && is_number(token) == 1) {
			x1 = atoi(token);
		} else {
			printf("Invalid command\n");
			return;
		}
		token = strtok(NULL, " \t\n");
		if (token && is_number(token) == 1) {
			y1 = atoi(token);
		} else {
			printf("Invalid command\n");
			return;
		}
		token = strtok(NULL, " \t\n");
		if (token && is_number(token) == 1) {
			x2 = atoi(token);
		} else {
			printf("Invalid command\n");
			return;
		}
		token = strtok(NULL, " \t\n");
		if (token && is_number(token) == 1) {
			y2 = atoi(token);
		} else {
			printf("Invalid command\n");
			return;
		}
		if (*selectat == 0) {
			printf("No image loaded\n");
		} else if (x1 < 0 || x1 > img->width || x2 < 0 || x2 > img->width) {
			printf("Invalid set of coordinates\n");
		} else if (y1 < 0 || y1 > img->height || y2 < 0 || y2 > img->height) {
			printf("Invalid set of coordinates\n");
		} else if (x1 == x2 && x1 == y1 && x1 == y2) {
			printf("Invalid set of coordinates\n");
		} else if (x1 == x2 || y1 == y2) {
			printf("Invalid set of coordinates\n");
		} else {
			if (x2 < x1) {
				int temp = x1;
				x1 = x2;
				x2 = temp;
			}
			if (y2 < y1) {
				int temp = y1;
				y1 = y2;
				y2 = temp;
			}
			img->x1 = x1;
			img->x2 = x2;
			img->y1 = y1;
			img->y2 = y2;
			printf("Selected %d %d %d %d\n", x1, y1, x2, y2);
		}
	} else if (strcmp(token, "ALL") == 0) {
		if (*selectat == 0)
			printf("No image loaded\n");
		else
			selectare_totala(img);
	} else {
		printf("Invalid command\n");
		return;
	}
}

void eliberare_imagine(imagine *img, int *selectat)
{
	if (img->tip[1] == '2' || img->tip[1] == '5') {
		for (int i = 0; i < img->height; i++)
			free(img->v[i]);
		free(img->v);
		img->v = NULL;
	} else if (img->tip[1] == '3' || img->tip[1] == '6') {
		for (int i = 0; i < img->height; i++) {
			free(img->R[i]);
			free(img->G[i]);
			free(img->B[i]);
		}
		free(img->R);
		img->R = NULL;
		free(img->G);
		img->G = NULL;
		free(img->B);
		img->B = NULL;
	}
	strcpy(img->tip, "");
	img->width = 0;
	img->height = 0;
	img->x1 = 0;
	img->x2 = 0;
	img->y1 = 0;
	img->y2 = 0;
	strcpy(img->alb, "");
	*selectat = 0;
}

void histograma(const int x, const int y, imagine *img)
{
	int fv[256] = {0};//fv val din matrice
	int nr_bin = 256 / y;
	int frecventa_val[256] = {0};//fv valori distincte
	for (int i = 0; i < img->height; i++)
		for (int j = 0; j < img->width; j++)
			fv[(int)img->v[i][j]]++;
	double max_frecventa = 0, fv_val = 0;
	int lungime = 0, k = 0;
	for (int i = 0; i < 256; i++) {
		fv_val += fv[i];
		k++;
		if (k == nr_bin) {
			if (fv_val > max_frecventa)
				max_frecventa = fv_val;
			frecventa_val[lungime] = fv_val;
			lungime++;
			k = 0;
			fv_val = 0;
		}
	}
	for (int i = 0; i < y ; i++) {
		int nr_stelute = floor(((double)frecventa_val[i] / max_frecventa) * x);
		printf("%d\t|\t", nr_stelute);
		for (int j = 0; j < nr_stelute; j++)
			printf("*");
		printf("\n");
	}
}

void HISTOGRAM(imagine *img, char *token, int *selectat)
{
	int x, y;
			token = strtok(NULL, " \t\n");
			if (token) {
				x = atoi(token);
			} else if (!token && *selectat == 1) {
				printf("Invalid command\n");
				return;
			}
			token = strtok(NULL, " \t\n");

			if (token) {
				y = atoi(token);
			} else if (!token && *selectat == 1) {
				printf("Invalid command\n");
				return;
			}
			token = strtok(NULL, " \t\n");
			if (token) {
				printf("Invalid command\n");
				return;
			}
			if (*selectat == 0)
				printf("No image loaded\n");
			else if (img->tip[1] == '3' || img->tip[1] == '6')
				printf("Black and white image needed\n");
			else
				histograma(x, y, img);
}

void crop(imagine *img)
{
	int new_w = img->x2 - img->x1;
	int new_h = img->y2 - img->y1;
	if (new_h != img->height || new_w != img->width) {
		if (img->tip[1] != '3' && img->tip[1] != '6') {
			unsigned char **new_val = malloc(new_h * sizeof(unsigned char *));
			for (int i = 0; i < new_h; i++)
				new_val[i] = malloc(new_w * sizeof(unsigned char));
			for (int i = 0; i < new_h; i++)
				for (int j = 0; j < new_w; j++)
					new_val[i][j] = img->v[img->y1 + i][j + img->x1];
			for (int i = 0; i < img->height; i++)
				free(img->v[i]);
			free(img->v);
			img->v = malloc(new_h * sizeof(unsigned char *));
			for (int i = 0; i < new_h; i++)
				img->v[i] = malloc(new_w * sizeof(unsigned char));
			for (int i = 0; i < new_h; i++)
				for (int j = 0; j < new_w; j++)
					img->v[i][j] = new_val[i][j];
			for (int i = 0; i < new_h; i++)
				free(new_val[i]);
			free(new_val);
		} else {
			unsigned char **new_R = malloc(new_h * sizeof(unsigned char *));
			unsigned char **new_G = malloc(new_h * sizeof(unsigned char *));
			unsigned char **new_B = malloc(new_h * sizeof(unsigned char *));
			for (int i = 0; i < new_h; i++) {
				new_R[i] = malloc(new_w * sizeof(unsigned char));
				new_G[i] = malloc(new_w * sizeof(unsigned char));
				new_B[i] = malloc(new_w * sizeof(unsigned char));
			}
			for (int i = 0; i < new_h; i++)
				for (int j = 0; j < new_w; j++)
					if (img->tip[1] == '3') {
						new_R[i][j] = img->R[img->y1 + i][j + img->x1];
						new_G[i][j] = img->G[img->y1 + i][j + img->x1];
						new_B[i][j] = img->B[img->y1 + i][j + img->x1];
					} else if (img->tip[1] == '6') {
						new_R[i][j] = img->R[img->y1 + i][j + img->x1];
						new_G[i][j] = img->G[img->y1 + i][j + img->x1];
						new_B[i][j] = img->B[img->y1 + i][j + img->x1];
					}
			for (int i = 0; i < img->height; i++) {
				free(img->R[i]);
				free(img->G[i]);
				free(img->B[i]);
			}
			free(img->R);
			free(img->G);
			free(img->B);
			img->R = malloc(new_h * sizeof(unsigned char *));
			img->G = malloc(new_h * sizeof(unsigned char *));
			img->B = malloc(new_h * sizeof(unsigned char *));
			for (int i = 0; i < new_h; i++) {
				img->R[i] = malloc(new_w * sizeof(unsigned char));
				img->G[i] = malloc(new_w * sizeof(unsigned char));
				img->B[i] = malloc(new_w * sizeof(unsigned char));
			}
			for (int i = 0; i < new_h; i++)
				for (int j = 0; j < new_w; j++) {
					img->R[i][j] = new_R[i][j];
					img->G[i][j] = new_G[i][j];
					img->B[i][j] = new_B[i][j];
				}
			for (int i = 0; i < new_h; i++) {
				free(new_R[i]);
				free(new_G[i]);
				free(new_B[i]);
			}
			free(new_R), free(new_G), free(new_B);
		}
		img->width = new_w;
		img->height = new_h;
		img->x1 = 0;
		img->y1 = 0;
		img->x2 = img->width;
		img->y2 = img->height;
	}
	printf("Image cropped\n");
}

int tot(imagine *img)
{
	if (img->x2 - img->x1 == img->width && img->y2 - img->y1 == img->height)
		return 1;
	else
		return 0;
}

//roteste la dreapta imaginea alb-negru cu 90 de grade
void rotatie_ab(imagine *img)
{
	int W = img->width;
	int H = img->height;
	unsigned char **mat_r = malloc(W * sizeof(unsigned char *));
	for (int i = 0; i < W; i++)
		mat_r[i] = malloc(H * sizeof(unsigned char));

	for (int j = 0; j < W; j++)
		for (int i = H - 1; i >= 0; i--)
			mat_r[j][H - 1 - i] = img->v[i][j];

	for (int i = 0; i < img->height; i++)
		free(img->v[i]);
	free(img->v);
	img->v = malloc(W * sizeof(unsigned char *));
	for (int i = 0; i < W; i++)
		img->v[i] = malloc(H * sizeof(unsigned char));
	for (int i = 0; i < W; i++)
		for (int j = 0; j < H; j++)
			img->v[i][j] = mat_r[i][j];
	for (int i = 0; i < W; i++)
		free(mat_r[i]);
	free(mat_r);
	img->width = H;
	img->height = W;
	int aux;
	aux = img->x2;
	img->x2 = img->y2;
	img->y2 = aux;
}

void swap(unsigned char *a, unsigned char *b)
{
	unsigned char temp = *a;
	*a = *b;
	*b = temp;
}

//roteste la dreapta o selectie a imaginii alb-negru cu 90 de grade
void rotatie_selectie_AB(imagine *img)
{
	int x1 = img->x1;
	int y1 = img->y1;
	int y2 = img->y2;

	for (int i = 0; i < (y2 - y1) / 2; i++) {
		for (int j = i; j + i < (y2 - y1) - 1; j++) {
			swap(&img->v[i + y1][j + x1],
				 &img->v[j + y1][(y2 - y1) - 1 - i + x1]);

			swap(&img->v[i + y1][j + x1],
				 &img->v[(y2 - y1) - 1 - i + y1][(y2 - y1) - 1 - j + x1]);

			swap(&img->v[i + y1][j + x1],
				 &img->v[(y2 - y1) - 1 - j + y1][i + x1]);
		}
	}
}

//roteste la dreapta imaginea colorata cu 90 de grade
void rotatie_rgb(imagine *img)
{
	int W = img->width;
	int H = img->height;
	unsigned char **mat_r_R = malloc(W * sizeof(unsigned char *));
	unsigned char **mat_r_G = malloc(W * sizeof(unsigned char *));
	unsigned char **mat_r_B = malloc(W * sizeof(unsigned char *));
	for (int i = 0; i < W; i++) {
		mat_r_R[i] = malloc(H * sizeof(unsigned char));
		mat_r_G[i] = malloc(H * sizeof(unsigned char));
		mat_r_B[i] = malloc(H * sizeof(unsigned char));
	}

	for (int j = 0; j < W; j++)
		for (int i = H - 1; i >= 0; i--) {
			mat_r_R[j][H - 1 - i] = img->R[i][j];
			mat_r_G[j][H - 1 - i] = img->G[i][j];
			mat_r_B[j][H - 1 - i] = img->B[i][j];
		}

	for (int i = 0; i < img->height; i++) {
		free(img->R[i]);
		free(img->G[i]);
		free(img->B[i]);
	}
	free(img->R);
	free(img->G);
	free(img->B);
	img->R = malloc(W * sizeof(unsigned char *));
	img->G = malloc(W * sizeof(unsigned char *));
	img->B = malloc(W * sizeof(unsigned char *));
	for (int i = 0; i < W; i++) {
		img->R[i] = malloc(H * sizeof(unsigned char));
		img->G[i] = malloc(H * sizeof(unsigned char));
		img->B[i] = malloc(H * sizeof(unsigned char));
	}
	for (int i = 0; i < W; i++)
		for (int j = 0; j < H; j++) {
			img->R[i][j] = mat_r_R[i][j];
			img->G[i][j] = mat_r_G[i][j];
			img->B[i][j] = mat_r_B[i][j];
		}
	for (int i = 0; i < W; i++) {
		free(mat_r_R[i]);
		free(mat_r_G[i]);
		free(mat_r_B[i]);
	}
	free(mat_r_R);
	free(mat_r_G);
	free(mat_r_B);
	img->width = H;
	img->height = W;
	int aux;
	aux = img->x2;
	img->x2 = img->y2;
	img->y2 = aux;
}

//roteste la dreapta o selectie a imaginii colorate cu 90 de grade
void rotatie_selectie_RGB(imagine *img)
{
	int x1 = img->x1;
	int y1 = img->y1;
	int y2 = img->y2;

	for (int i = 0; i < (y2 - y1) / 2; i++) {
		for (int j = i; j + i < (y2 - y1) - 1; j++) {
			swap(&img->R[i + y1][j + x1],
				 &img->R[j + y1][(y2 - y1) - 1 - i + x1]);
			swap(&img->G[i + y1][j + x1],
				 &img->G[j + y1][(y2 - y1) - 1 - i + x1]);
			swap(&img->B[i + y1][j + x1],
				 &img->B[j + y1][(y2 - y1) - 1 - i + x1]);

			swap(&img->R[i + y1][j + x1],
				 &img->R[(y2 - y1) - 1 - i + y1][(y2 - y1) - 1 - j + x1]);
			swap(&img->G[i + y1][j + x1],
				 &img->G[(y2 - y1) - 1 - i + y1][(y2 - y1) - 1 - j + x1]);
			swap(&img->B[i + y1][j + x1],
				 &img->B[(y2 - y1) - 1 - i + y1][(y2 - y1) - 1 - j + x1]);

			swap(&img->R[i + y1][j + x1],
				 &img->R[(y2 - y1) - 1 - j + y1][i + x1]);
			swap(&img->G[i + y1][j + x1],
				 &img->G[(y2 - y1) - 1 - j + y1][i + x1]);
			swap(&img->B[i + y1][j + x1],
				 &img->B[(y2 - y1) - 1 - j + y1][i + x1]);
		}
	}

}

void rotatie_RGB(imagine *img, int angle)
{
	if (angle < 0)
		angle = 360 + angle;
	for (int i = 0; i < angle / 90; i++) {
		if (tot(img))
			rotatie_rgb(img);
		else
			rotatie_selectie_RGB(img);
	}
}

void rotatie_AB(imagine *img, int angle)
{
	if (angle < 0)
		angle = 360 + angle;
	for (int i = 0; i < angle / 90; i++)
		if (tot(img))
			rotatie_ab(img);
		else
			rotatie_selectie_AB(img);
}

void ROTATE(imagine *img, char *token, const int selectat)
{
	int angle;
	token = strtok(NULL, " \t\n");
	if (token) {
		angle = atoi(token);
	} else {
		printf("Invalid command\n");
		return;
	}
	token = strtok(NULL, " \t\n");
	if (token) {
		printf("Invalid command\n");
		return;
	}
	if (selectat == 0) {
		printf("No image loaded\n");
		return;
	} else if (((angle >= -360 && angle <= 360) && (angle % 90 != 0))) {
		printf("Unsupported rotation angle\n");
		return;
	} else if (angle < -360 || angle > 360) {
		printf("Unsupported rotation angle\n");
	} else if ((img->x2 - img->x1) != (img->y2 - img->y1) && tot(img) == 0) {
		printf("The selection must be square\n");
		return;
	} else if (angle == -360 || angle == 360 || angle == 0) {
		printf("Rotated %d\n", angle);
		return;
	} else if (angle != -360 && angle != 360 && angle != 0) {
		if (img->tip[1] == '3' || img->tip[1] == '6')
			rotatie_RGB(img, angle);
		else
			rotatie_AB(img, angle);
		printf("Rotated %d\n", angle);
	}
}

void egalizare_imagine(imagine *img)
{
	int fv[256] = {0};
	int s[256] = {0};//suma frecventelor din binuri
	for (int i = 0; i < img->height; i++)
		for (int j = 0; j < img->width; j++)
			fv[img->v[i][j]]++;

	for (int i = 0; i < 256; i++)
		if (i == 0)
			s[i] = fv[i];
		else
			s[i] = s[i - 1] + fv[i];

	for (int i = 0; i < img->height; i++)
		for (int j = 0; j < img->width; j++) {
			double l = 0;//valoarea
			l = (double)s[img->v[i][j]] * 255 / (img->height * img->width);
			l = round(l);
			l = (l < 0) ? 0 : ((l > 255) ? 255 : l);
			img->v[i][j] = l;
		}
	printf("Equalize done\n");
}

void EDGE(imagine *img, char **new_R, char **new_G, char **new_B)
{
	int edge[3][3] = {{-1, -1, -1}, {-1, 8, -1}, {-1, -1, -1}};
		int dim1 = 0, dim2 = 0, dim3 = 0, dim4 = 0;
		if (img->x2 < img->width)
			dim2 = img->x2 - 1;
		else
			dim2 = img->x2 - 2;
		if (img->y2 < img->height)
			dim1 = img->y2 - 1;
		else
			dim1 = img->y2 - 2;
		if (img->x1 == 0)
			dim3 = 1;
		else
			dim3 = img->x1;
		if (img->y1 == 0)
			dim4 = 1;
		else
			dim4 = img->y1;
		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				double val_R = 0, val_G = 0, val_B = 0;
				val_R += edge[0][0] * img->R[i - 1][j - 1];
				val_R += edge[0][1] * img->R[i - 1][j];
				val_R += edge[0][2] * img->R[i - 1][j + 1];
				val_R += edge[1][0] * img->R[i][j - 1];
				val_R += edge[1][1] * img->R[i][j];
				val_R += edge[1][2] * img->R[i][j + 1];
				val_R += edge[2][0] * img->R[i + 1][j - 1];
				val_R += edge[2][1] * img->R[i + 1][j];
				val_R += edge[2][2] * img->R[i + 1][j + 1];

				val_G += edge[0][0] * img->G[i - 1][j - 1];
				val_G += edge[0][1] * img->G[i - 1][j];
				val_G += edge[0][2] * img->G[i - 1][j + 1];
				val_G += edge[1][0] * img->G[i][j - 1];
				val_G += edge[1][1] * img->G[i][j];
				val_G += edge[1][2] * img->G[i][j + 1];
				val_G += edge[2][0] * img->G[i + 1][j - 1];
				val_G += edge[2][1] * img->G[i + 1][j];
				val_G += edge[2][2] * img->G[i + 1][j + 1];

				val_B += edge[0][0] * img->B[i - 1][j - 1];
				val_B += edge[0][1] * img->B[i - 1][j];
				val_B += edge[0][2] * img->B[i - 1][j + 1];
				val_B += edge[1][0] * img->B[i][j - 1];
				val_B += edge[1][1] * img->B[i][j];
				val_B += edge[1][2] * img->B[i][j + 1];
				val_B += edge[2][0] * img->B[i + 1][j - 1];
				val_B += edge[2][1] * img->B[i + 1][j];
				val_B += edge[2][2] * img->B[i + 1][j + 1];

				val_R = (val_R < 0) ? 0 : ((val_R > 255) ? 255 : val_R);
				val_G = (val_G < 0) ? 0 : ((val_G > 255) ? 255 : val_G);
				val_B = (val_B < 0) ? 0 : ((val_B > 255) ? 255 : val_B);

				new_R[i][j] = round(val_R);
				new_G[i][j] = round(val_G);
				new_B[i][j] = round(val_B);
			}
		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				img->R[i][j] = new_R[i][j];
				img->G[i][j] = new_G[i][j];
				img->B[i][j] = new_B[i][j];
			}
}

void SHARPEN(imagine *img, char **new_R, char **new_G, char **new_B)
{
	int sharpen[3][3] = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
		int dim1 = 0, dim2 = 0, dim3 = 0, dim4 = 0;
		if (img->x2 < img->width)
			dim2 = img->x2 - 1;
		else
			dim2 = img->x2 - 2;

		if (img->y2 < img->height)
			dim1 = img->y2 - 1;
		else
			dim1 = img->y2 - 2;

		if (img->x1 == 0)
			dim3 = 1;
		else
			dim3 = img->x1;
		if (img->y1 == 0)
			dim4 = 1;
		else
			dim4 = img->y1;

		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				double val_R = 0, val_G = 0, val_B = 0;

				val_R += sharpen[0][1] * img->R[i - 1][j];
				val_R += sharpen[1][0] * img->R[i][j - 1];
				val_R += sharpen[1][1] * img->R[i][j];
				val_R += sharpen[1][2] * img->R[i][j + 1];
				val_R += sharpen[2][1] * img->R[i + 1][j];

				val_G += sharpen[0][1] * img->G[i - 1][j];
				val_G += sharpen[1][0] * img->G[i][j - 1];
				val_G += sharpen[1][1] * img->G[i][j];
				val_G += sharpen[1][2] * img->G[i][j + 1];
				val_G += sharpen[2][1] * img->G[i + 1][j];

				val_B += sharpen[0][1] * img->B[i - 1][j];
				val_B += sharpen[1][0] * img->B[i][j - 1];
				val_B += sharpen[1][1] * img->B[i][j];
				val_B += sharpen[1][2] * img->B[i][j + 1];
				val_B += sharpen[2][1] * img->B[i + 1][j];

				val_R = (val_R < 0) ? 0 : ((val_R > 255) ? 255 : val_R);
				val_G = (val_G < 0) ? 0 : ((val_G > 255) ? 255 : val_G);
				val_B = (val_B < 0) ? 0 : ((val_B > 255) ? 255 : val_B);

				new_R[i][j] = round(val_R);
				new_G[i][j] = round(val_G);
				new_B[i][j] = round(val_B);
			}
		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				img->R[i][j] = new_R[i][j];
				img->G[i][j] = new_G[i][j];
				img->B[i][j] = new_B[i][j];
			}
}

void BLUR(imagine *img, char **new_R, char **new_G, char **new_B)
{
	int blur[3][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
		int dim1 = 0, dim2 = 0, dim3 = 0, dim4 = 0;
		if (img->x2 < img->width)
			dim2 = img->x2 - 1;
		else
			dim2 = img->x2 - 2;

		if (img->y2 < img->height)
			dim1 = img->y2 - 1;
		else
			dim1 = img->y2 - 2;

		if (img->x1 == 0)
			dim3 = 1;
		else
			dim3 = img->x1;
		if (img->y1 == 0)
			dim4 = 1;
		else
			dim4 = img->y1;

		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				double val_R = 0, val_G = 0, val_B = 0;
				val_R += blur[0][0] * img->R[i - 1][j - 1];
				val_R += blur[0][1] * img->R[i - 1][j];
				val_R += blur[0][2] * img->R[i - 1][j + 1];
				val_R += blur[1][0] * img->R[i][j - 1];
				val_R += blur[1][1] * img->R[i][j];
				val_R += blur[1][2] * img->R[i][j + 1];
				val_R += blur[2][0] * img->R[i + 1][j - 1];
				val_R += blur[2][1] * img->R[i + 1][j];
				val_R += blur[2][2] * img->R[i + 1][j + 1];

				val_G += blur[0][0] * img->G[i - 1][j - 1];
				val_G += blur[0][1] * img->G[i - 1][j];
				val_G += blur[0][2] * img->G[i - 1][j + 1];
				val_G += blur[1][0] * img->G[i][j - 1];
				val_G += blur[1][1] * img->G[i][j];
				val_G += blur[1][2] * img->G[i][j + 1];
				val_G += blur[2][0] * img->G[i + 1][j - 1];
				val_G += blur[2][1] * img->G[i + 1][j];
				val_G += blur[2][2] * img->G[i + 1][j + 1];

				val_B += blur[0][0] * img->B[i - 1][j - 1];
				val_B += blur[0][1] * img->B[i - 1][j];
				val_B += blur[0][2] * img->B[i - 1][j + 1];
				val_B += blur[1][0] * img->B[i][j - 1];
				val_B += blur[1][1] * img->B[i][j];
				val_B += blur[1][2] * img->B[i][j + 1];
				val_B += blur[2][0] * img->B[i + 1][j - 1];
				val_B += blur[2][1] * img->B[i + 1][j];
				val_B += blur[2][2] * img->B[i + 1][j + 1];

				new_R[i][j] = round(val_R / 9);
				new_G[i][j] = round(val_G / 9);
				new_B[i][j] = round(val_B / 9);
			}
		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				img->R[i][j] = new_R[i][j];
				img->G[i][j] = new_G[i][j];
				img->B[i][j] = new_B[i][j];
			}
}

void GAUSSIAN_BLUR(imagine *img, char **new_R, char **new_G, char **new_B)
{
	int gaussian_blur[3][3] = {{1, 2, 1}, {2, 4, 2}, {1, 2, 1}};
		int dim1 = 0, dim2 = 0, dim3 = 0, dim4 = 0;
		if (img->x2 < img->width)
			dim2 = (img->x2) - 1;
		else
			dim2 = img->x2 - 2;

		if (img->y2 < img->height)
			dim1 = (img->y2) - 1;
		else
			dim1 = img->y2 - 2;

		if (img->x1 == 0)
			dim3 = 1;
		else
			dim3 = img->x1;
		if (img->y1 == 0)
			dim4 = 1;
		else
			dim4 = img->y1;

		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				double val_R = 0, val_G = 0, val_B = 0;
				val_R += gaussian_blur[0][0] * img->R[i - 1][j - 1];
				val_R += gaussian_blur[0][1] * img->R[i - 1][j];
				val_R += gaussian_blur[0][2] * img->R[i - 1][j + 1];
				val_R += gaussian_blur[1][0] * img->R[i][j - 1];
				val_R += gaussian_blur[1][1] * img->R[i][j];
				val_R += gaussian_blur[1][2] * img->R[i][j + 1];
				val_R += gaussian_blur[2][0] * img->R[i + 1][j - 1];
				val_R += gaussian_blur[2][1] * img->R[i + 1][j];
				val_R += gaussian_blur[2][2] * img->R[i + 1][j + 1];

				val_G += gaussian_blur[0][0] * img->G[i - 1][j - 1];
				val_G += gaussian_blur[0][1] * img->G[i - 1][j];
				val_G += gaussian_blur[0][2] * img->G[i - 1][j + 1];
				val_G += gaussian_blur[1][0] * img->G[i][j - 1];
				val_G += gaussian_blur[1][1] * img->G[i][j];
				val_G += gaussian_blur[1][2] * img->G[i][j + 1];
				val_G += gaussian_blur[2][0] * img->G[i + 1][j - 1];
				val_G += gaussian_blur[2][1] * img->G[i + 1][j];
				val_G += gaussian_blur[2][2] * img->G[i + 1][j + 1];

				val_B += gaussian_blur[0][0] * img->B[i - 1][j - 1];
				val_B += gaussian_blur[0][1] * img->B[i - 1][j];
				val_B += gaussian_blur[0][2] * img->B[i - 1][j + 1];
				val_B += gaussian_blur[1][0] * img->B[i][j - 1];
				val_B += gaussian_blur[1][1] * img->B[i][j];
				val_B += gaussian_blur[1][2] * img->B[i][j + 1];
				val_B += gaussian_blur[2][0] * img->B[i + 1][j - 1];
				val_B += gaussian_blur[2][1] * img->B[i + 1][j];
				val_B += gaussian_blur[2][2] * img->B[i + 1][j + 1];

				new_R[i][j] = round(val_R / 16);
				new_G[i][j] = round(val_G / 16);
				new_B[i][j] = round(val_B / 16);
			}
		for (int i = dim4; i <= dim1; i++)
			for (int j = dim3; j <= dim2; j++) {
				img->R[i][j] = new_R[i][j];
				img->G[i][j] = new_G[i][j];
				img->B[i][j] = new_B[i][j];
			}
}

void apply(imagine *img, const char *parametru)
{
	char **new_R = malloc(img->height * sizeof(char *));
	char **new_G = malloc(img->height * sizeof(char *));
	char **new_B = malloc(img->height * sizeof(char *));

	for (int i = 0; i < img->height; i++) {
		new_R[i] = malloc(img->width * sizeof(char));
		new_G[i] = malloc(img->width * sizeof(char));
		new_B[i] = malloc(img->width * sizeof(char));
	}

	if (strcmp(parametru, "EDGE") == 0) {
		EDGE(img, new_R, new_G, new_B);
		printf("APPLY %s done\n", parametru);
	} else if (strcmp(parametru, "SHARPEN") == 0) {
		SHARPEN(img, new_R, new_G, new_B);
		printf("APPLY %s done\n", parametru);
	} else if (strcmp(parametru, "BLUR") == 0) {
		BLUR(img, new_R, new_G, new_B);
		printf("APPLY %s done\n", parametru);
	} else if (strcmp(parametru, "GAUSSIAN_BLUR") == 0) {
		GAUSSIAN_BLUR(img, new_R, new_G, new_B);
		printf("APPLY %s done\n", parametru);
	} else {
		printf("APPLY parameter invalid\n");
	}
	for (int i = 0; i < img->height; i++) {
		free(new_R[i]);
		free(new_G[i]);
		free(new_B[i]);
	}
	free(new_R);
	free(new_G);
	free(new_B);
}

void salvare_imagine(char *filename, imagine *img, const char *ascii)
{
	FILE *file = NULL;
	if (strcmp(ascii, "ascii") == 0) {
		file = fopen(filename, "wt");
		if (!file) {
			printf("Failed to open%s\n", filename);
			return;
		}
		if (img->tip[1] == '2' || img->tip[1] == '5')
			fprintf(file, "%s", "P2");
		else if (img->tip[1] == '3' || img->tip[1] == '6')
			fprintf(file, "%s", "P3");
		fprintf(file, "\n");
		fprintf(file, "%d %d", img->width, img->height);
		fprintf(file, "\n");
		fprintf(file, "%s", img->alb);
		// fprintf(file,"\n");

		if (img->tip[1] == '2' || img->tip[1] == '5')
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++)
					fprintf(file, "%d ", img->v[i][j]);
				fprintf(file, "\n");
			}
		else if (img->tip[1] == '3' || img->tip[1] == '6') {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					fprintf(file, "%d ", img->R[i][j]);
					fprintf(file, "%d ", img->G[i][j]);
					fprintf(file, "%d ", img->B[i][j]);
				}
				fprintf(file, "\n");
			}
		}
	} else {
		file = fopen(filename, "wb");
		if (!file) {
			printf("Failed to open%s\n", filename);
			return;
		}
		if (img->tip[1] == '2' || img->tip[1] == '5')
			fprintf(file, "%s", "P5");
		else if (img->tip[1] == '3' || img->tip[1] == '6')
			fprintf(file, "%s", "P6");
		fprintf(file, "\n");
		fprintf(file, "%d %d", img->width, img->height);
		fprintf(file, "\n");
		fprintf(file, "%s", img->alb);

		if (img->tip[1] == '2' || img->tip[1] == '5')
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++)
					fwrite(&img->v[i][j], sizeof(unsigned char), 1, file);
			}
		else if (img->tip[1] == '3' || img->tip[1] == '6') {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					fwrite(&img->R[i][j], sizeof(unsigned char), 1, file);
					fwrite(&img->G[i][j], sizeof(unsigned char), 1, file);
					fwrite(&img->B[i][j], sizeof(unsigned char), 1, file);
				}
			}
		}
	}
	printf("Saved %s\n", filename);
	fclose(file);
}

void EQUALIZE(imagine *img, char *token, int *selectat)
{
	token = strtok(NULL, " \t\n");
	if (token != 0) {
		printf("Invalid command\n");
		return;
	} else if (*selectat == 0) {
		printf("No image loaded\n");
	} else if (img->tip[1] == '3' || img->tip[1] == '6') {
		printf("Black and white image needed\n");
	} else {
		egalizare_imagine(img);
	}
}

void CROP(imagine *img, char *token, int *selectat)
{
	token = strtok(NULL, " \t\n");
	if (token) {
		printf("Invalid command\n");
		return;
	} else if (*selectat == 0) {
		printf("No image loaded\n");
	} else {
		crop(img);
	}
}

void APPLY(imagine *img, char *token, int *selectat)
{
	char parametru[50];
	token = strtok(NULL, " \t\n");
	if (token) {
		strcpy(parametru, token);
	} else if (*selectat) {
		printf("Invalid command\n");
		return;
	}
	if (*selectat == 0)
		printf("No image loaded\n");
	else if (img->tip[1] == '2' || img->tip[1] == '5')
		printf("Easy, Charlie Chaplin\n");
	else
		apply(img, parametru);
}

void SAVE(imagine *img, char *token, int *selectat)
{
	char filename[100] = "";
	char ascii[10] = "";
	token = strtok(NULL, " \t\n");
	if (token)
		strcpy(filename, token);
	else
		printf("Invalid command\n");

	token = strtok(NULL, " \t\n");
	if (token)
		strcpy(ascii, token);
	if (*selectat == 0)
		printf("No image loaded\n");
	else
		salvare_imagine(filename, img, ascii);
}

int main(void)
{
	int selectat = 0;
	imagine img;

	while (1) {
		char comanda[50];
		char sir[150];
		fgets(sir, sizeof(sir), stdin);
		char *token = strtok(sir, " \t\n");
		if (!token) {
			printf("Invalid command\n");
			continue;
		}
		strcpy(comanda, token);
		if (strcmp(comanda, "LOAD") == 0) {
			if (selectat)
				eliberare_imagine(&img, &selectat);
			char filename[100];
			token = strtok(NULL, " \t\n");
			if (token) {
				strcpy(filename, token);
				incarcare_imagine(filename, &img, &selectat);
			} else {
				printf("Invalid command\n");
			}
		} else if (strcmp(comanda, "SELECT") == 0) {
			selectare(&img, token, &selectat);
		} else if (strcmp(comanda, "HISTOGRAM") == 0) {
			HISTOGRAM(&img, token, &selectat);
		} else if (strcmp(comanda, "EQUALIZE") == 0) {
			EQUALIZE(&img, token, &selectat);
		} else if (strcmp(comanda, "ROTATE") == 0) {
			ROTATE(&img, token, selectat);
		} else if (strcmp(comanda, "CROP") == 0) {
			CROP(&img, token, &selectat);
		} else if (strcmp(comanda, "APPLY") == 0) {
			APPLY(&img, token, &selectat);
		} else if (strcmp(comanda, "SAVE") == 0) {
			SAVE(&img, token, &selectat);
		} else if (strcmp(comanda, "EXIT") == 0) {
			token = strtok(NULL, " \t\n");
			if (token) {
				printf("Invalid command");
				continue;
			} else if (selectat == 0) {
				printf("No image loaded");
				eliberare_imagine(&img, &selectat);
				exit(0);
			} else {
				eliberare_imagine(&img, &selectat);
				exit(0);
			}
		} else {
			printf("Invalid command\n");
		}
	}

	return 0;
}
