//PAVEL ADRIAN-SIMONE 315 CA
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define LINE_LENGTH 1000
#define COMMAND_LENGTH 40
#define MAX_HISTROGRAM_SIZE 256

typedef struct {
    double red;
    double green;
    double blue;
} rgb_t;

typedef struct {
    int x1; 
    int x2;
    int y1; 
    int y2;
} selection_t;

typedef struct {
    char type[10];
    int lines, columns;
    selection_t selection;
    rgb_t **matrix_pixel;
} image_t;

rgb_t **alloc_matrix_pixel_rgb(int lines, int columns)
{
	rgb_t **matrix_pixel_rgb =
		(rgb_t **)malloc(lines * sizeof(rgb_t *));

	if (!matrix_pixel_rgb) {
		fprintf(stderr, "Lines allocatio failed!\n");
		return NULL;
	}

	for (int i = 0; i < lines; ++i) {
		matrix_pixel_rgb[i] = (rgb_t *)
							malloc(columns * sizeof(rgb_t));

		if (!matrix_pixel_rgb[i]) {
			fprintf(stderr, "Lines allocation failed!\n");

			for (int j = 0; j < i; ++j) {
				free(matrix_pixel_rgb[j]);
			}

			free(matrix_pixel_rgb);
			return NULL;
		}
	}
	return matrix_pixel_rgb;
}

/*void skip_comments(FILE *file)
{
    char line[LINE_LENGTH], first_character;

    while (fscanf(file, "%c", &first_character) == 1) {

        if (first_character == '#') {

            fgets(line, LINE_LENGTH, file);
        }
    }

}*/

/*void skip_comments(FILE* file)
{
    char line[100];
    fgets(line, sizeof(line), file);
    while (line[0] == '#') { // Skip comments
        fgets(line, sizeof(line), file);
    }
}*/

/*void skip_comments(FILE *file)
{
    char line[LINE_LENGTH];
    char c;
    
    while ((c = fgetc(file)) != EOF) {
        if (c == '#') {
            fgets(line, LINE_LENGTH, file);
        } else {
            ungetc(c, file);
            break;
        }
    }
}*/

void skip_comments(FILE *input_file) {
    char ch;
    while ((ch = fgetc(input_file)) == '#') {
        while (ch != '\n' && ch != EOF) {
            ch = fgetc(input_file);
        }
    }
    // Păstrăm caracterul citit (nu mai este comentariu)
    if (ch != EOF) {
        ungetc(ch, input_file);
    }
}

int clamp(int value, int min, int max)
{
    if (value < min ) {
        return min;
    }

    if (value > max) {
        return max;
    }

    return value;
}

int my_round(double value) {
    int result;
    result = (int)(value + 0.5);
    return result;
}

rgb_t **alloc_matrix_pixel(int lines, int columns)
{
	rgb_t **matrix_pixel =
		(rgb_t **)malloc(lines * sizeof(rgb_t *));

	if (!matrix_pixel) {
		fprintf(stderr, "Lines allocation failed!\n");
		return NULL;
	}

	for (int i = 0; i < lines; ++i) {
		matrix_pixel[i] = (rgb_t *)
							malloc(columns * sizeof(rgb_t));

		if (!matrix_pixel[i]) {
			fprintf(stderr, "Columns allocation failed!\n");

			for (int j = 0; j < i; ++j) {
				free(matrix_pixel[j]);
			}

			free(matrix_pixel);
			return NULL;
		}
	}
	return matrix_pixel;
}

void free_matrix_rgb(image_t *image)
{
    if (!image || !image->matrix_pixel) {
        return;
    } else {
        for (int i = 0; i < image->lines; ++i) {
            free(image->matrix_pixel[i]);
        }
        free(image->matrix_pixel);
        //image->matrix_pixel = NULL;
    }
}

void read_image(image_t *image, FILE *input_file)
{
    int is_ascii = 0, is_gray = 0, color_value;
    //skip_comments(input_file);

    if (fscanf(input_file, "%s", image->type) != 1) {
        printf("pa aici 0\n");
        image->columns = -1;
        return;
    }
    //skip_comments(input_file);

    if (fscanf(input_file,"%d %d", &image->columns, &image->lines) != 2) {
        image->columns = -1;
        printf("pa aici 2\n");
        return;
    }
    //skip_comments(input_file);

    if(fscanf(input_file, "%d", &color_value) != 1) {
        image->columns = -1;
        printf("pa aici 4\n");
        return;
    }

    //skip_comments(input_file);

    if (color_value != 255) {
        image->columns = -1;
        printf("pa aici 5\n");
        return;
    }

    switch (image->type[1]) {
    case '2' :
        is_ascii = 1;
        is_gray = 1;
        break;
    case '3' :
        is_ascii = 1;
        break;
    case '5' :
        is_gray = 1;
        break;
    case '6' :
        is_ascii = 0;
        break;    
    default:
    printf("pa aici 10\n");
        image->columns = -1;
        break;
    }

    image->matrix_pixel = alloc_matrix_pixel(image->lines, image->columns);

    if (!image->matrix_pixel) {
        fprintf(stderr, "Pixel matrix allocation failed!\n");
        image->columns = -1;
        printf("pa aici 6\n");
        return;
    }

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            if(is_ascii == 1 && is_gray == 1) {
                double gray;

                if(fscanf(input_file, "%lf", &gray) != 1) {
                    printf("pa aici 11\n");
                    image->columns = -1;
                    return;
                }

                image->matrix_pixel[i][j].red = gray;
                image->matrix_pixel[i][j].green = gray;
                image->matrix_pixel[i][j].blue = gray;
            } else if (is_ascii == 1) {
                double red, green, blue;

                if(fscanf(input_file, "%lf %lf %lf", &red, &green, &blue) !=3) {
                    printf("pa aici 12\n");
                    image->columns = -1;
                    return;
                }

                image->matrix_pixel[i][j].red = red;
                image->matrix_pixel[i][j].green = green;
                image->matrix_pixel[i][j].blue = blue;
            } else if(is_gray == 1) {
                unsigned char gray_pixel;

                if(fread(&gray_pixel, 1, 1, input_file) != 1) {
                    image->columns = -1;
                    return;
                }

                image->matrix_pixel[i][j].red = (double)gray_pixel;
                image->matrix_pixel[i][j].green = (double)gray_pixel;
                image->matrix_pixel[i][j].blue = (double)gray_pixel;
            } else {
                /*unsigned char rgb_pixel[3];

                if(fread(&rgb_pixel, 1, 3,input_file) != 3) {
                    image->columns = -1;
                    return;
                }

                image->matrix_pixel[i][j].red = (double)rgb_pixel[0];
                image->matrix_pixel[i][j].green = (double)rgb_pixel[1];
                image->matrix_pixel[i][j].blue = (double)rgb_pixel[2];*/
                unsigned char r, g, b;
    
                if(fread(&r, 1, 1, input_file) != 1 ||
                fread(&g, 1, 1, input_file) != 1 ||
                fread(&b, 1, 1, input_file) != 1) {
                    image->columns = -1;
                    return;
                }
                
                image->matrix_pixel[i][j].red = (double)r;
                image->matrix_pixel[i][j].green = (double)g;
                image->matrix_pixel[i][j].blue = (double)b;
            }
            
        }
    }

    image->selection.x1 = 0;
    image->selection.y1 = 0;
    image->selection.x2 = image->columns;
    image->selection.y2 = image->lines;
}

void load_image(char *file_name, image_t *image)
{
    /*if (image->matrix_pixel) {
        free_matrix_rgb(image);
        image->matrix_pixel = NULL;
    }*/

    FILE* input_file = fopen(file_name, "rb");

    if (!input_file) {
        if (image->matrix_pixel) {
            free_matrix_rgb(image);
            image->matrix_pixel = NULL;
        }
        printf("Failed to load %s\n", file_name);
        return;
    }

    //skip_comments(input_file);

    if (image->matrix_pixel) {
        free_matrix_rgb(image);
        image->matrix_pixel = NULL;
    }

    read_image(image, input_file);

    if (image->columns == -1) {
        printf("Failed to load de la coloane %s\n", file_name);
        fclose(input_file);
        return;
    }

    printf("Loaded %s\n", file_name);

    fclose(input_file);
}

void save_image(image_t *image, char *file_name, int is_ascii)
{
    //int row = 0;

    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    FILE* output_file = fopen(file_name, "wb");

    if (!output_file) {
        fprintf(stderr, "Saved failed %s\n", file_name);
        return;
    }
    
    switch (image->type[1]) {
    case '2' :
        if (is_ascii == 0) {
            fprintf(output_file, "P5\n");
        } else {
        fprintf(output_file, "P2\n");
        }
        break;
    case '3' :
        if (is_ascii == 0) {
            fprintf(output_file, "P6\n");
        } else {
        fprintf(output_file, "P3\n");
        }
        break;
    case '5' :
    if (is_ascii == 1) {
            fprintf(output_file, "P2\n");
        } else {
        fprintf(output_file, "P5\n");
        }
        break;
    case '6' :
        if (is_ascii == 1) {
            fprintf(output_file, "P3\n");
        } else {
        fprintf(output_file, "P6\n");
        }
        break;    
    default:
        fprintf(stderr, "Bad image type\n");
        fclose(output_file);
        return;
    }

    fprintf(output_file, "%d %d\n255\n", image->columns, image->lines);
    
    /*if(fprintf(output_file, "P%c\n%d %d\n255\n",image->type[1], image->columns, image->lines) < 0) {
        printf("EROORR PRITING TYPE\n");
    }*/

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            if (is_ascii) {
                if (image->type[1] == '2' || image->type[1] == '5') {
                    fprintf(output_file, "%d ", clamp((int)image->matrix_pixel[i][j].red, 0, 255));
                    /*if (j < image->columns - 1) {
                        fprintf(output_file, " ");
                    //fprintf(output_file, "%d ", (int)image->matrix_pixel[i][j].red);
                    }*/
                } else {
                    fprintf(output_file, "%d %d %d ", 
                    clamp((int)image->matrix_pixel[i][j].red, 0, 255),//aici
                    clamp((int)image->matrix_pixel[i][j].green, 0, 255),
                    clamp((int)image->matrix_pixel[i][j].blue, 0, 255));
                    /*(int)image->matrix_pixel[i][j].red,
                    (int)image->matrix_pixel[i][j].green,
                    (int)image->matrix_pixel[i][j].blue);*/
                    /*if (j < image->columns - 1) {
                        fprintf(output_file, " ");
                    }*/
                    //row = 1;
                }
            } else {
                unsigned char gray_value;
                if (image->type[1] == '2' || image->type[1] == '5') {
                    //gray_value = clamp(image->matrix_pixel[i][j].red, 0, 255);
                    /*gray_value = image->matrix_pixel[i][j].red;
                    fwrite(&gray_value, 1, 1, output_file);*/
                    gray_value = (unsigned char)clamp((int)image->matrix_pixel[i][j].red, 0, 255);
                    fwrite(&gray_value, sizeof(unsigned char), 1, output_file);

                } else {
                    /*unsigned char red_value, green_value, blue_value;
                    red_value = (unsigned char)clamp(image->matrix_pixel[i][j].red, 0, 255);
                    green_value = (unsigned char)clamp(image->matrix_pixel[i][j].green, 0, 255);
                    blue_value = (unsigned char)clamp(image->matrix_pixel[i][j].blue, 0, 255);

                    red_value = (unsigned char)(image->matrix_pixel[i][j].red);
                    green_value = (unsigned char)(image->matrix_pixel[i][j].green);
                    blue_value = (unsigned char)(image->matrix_pixel[i][j].blue);

                    fwrite(&red_value, 1, 1, output_file);
                    fwrite(&green_value, 1, 1, output_file);
                    fwrite(&blue_value, 1, 1, output_file);*/

                    unsigned char rgb[3];
                    rgb[0] = (unsigned char)clamp((int)image->matrix_pixel[i][j].red, 0, 255);
                    rgb[1] = (unsigned char)clamp((int)image->matrix_pixel[i][j].green, 0, 255);
                    rgb[2] = (unsigned char)clamp((int)image->matrix_pixel[i][j].blue, 0, 255);
                    fwrite(rgb, sizeof(unsigned char), 3, output_file);
                }
            }
        }

        if (is_ascii) {
            fprintf(output_file, "\n");
        }
    }

    fclose(output_file);
    printf("Saved %s\n", file_name);
}

/*void save_image(image_t *image, char *file_name, int is_ascii)
{

    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    FILE* output_file = fopen(file_name, "wb");

    if (!output_file) {
        fprintf(stderr, "Saved failed %s\n", file_name);
        return;
    }
    
    switch (image->type[1]) {
    case '2' :
        fprintf(output_file, "P2\n");
        break;
    case '3' :
        fprintf(output_file, "P3\n");
        break;
    case '5' :
        fprintf(output_file, "P5\n");
        break;
    case '6' :
       fprintf(output_file, "P6\n");
        break;    
    default:
        fprintf(stderr, "Bad image type\n");
        fclose(output_file);
        return;
    }

    fprintf(output_file, "%d %d\n255\n", image->columns, image->lines);

    for (int i = 0; i < image->columns; ++i) {
        for (int j = 0; j < image->lines; ++j) {
            if (is_ascii) {
                if (image->type[1] == '2' || image->type[1] == '5') {
                    fprintf(output_file, "%d", (int)image->matrix_pixel[i][j].red);
                    if (j < image->lines - 1) {
                        fprintf(output_file, " ");
                    }
                } else {
                    fprintf(output_file, "%d %d %d", 
                    (int)image->matrix_pixel[i][j].red, 
                    (int)image->matrix_pixel[i][j].green, 
                    (int)image->matrix_pixel[i][j].blue);
                    if (j < image->lines - 1) {
                        fprintf(output_file, " ");
                    }
                }
            } else {
                unsigned char gray_value;
                if (image->type[1] == '2' || image->type[1] == '5') {
                    gray_value = clamp(image->matrix_pixel[i][j].red, 0, 255);
                    fwrite(&gray_value, 1, 1, output_file);
                } else {
                    unsigned char red_value, green_value, blue_value;
                    red_value = (unsigned char)clamp(image->matrix_pixel[i][j].red, 0, 255);
                    green_value = (unsigned char)clamp(image->matrix_pixel[i][j].green, 0, 255);
                    blue_value = (unsigned char)clamp(image->matrix_pixel[i][j].blue, 0, 255);

                    fwrite(&red_value, 1, 1, output_file);
                    fwrite(&green_value, 1, 1, output_file);
                    fwrite(&blue_value, 1, 1, output_file);
                }
            }
        }

        if (is_ascii) {
            fprintf(output_file, "\n");
        }
    }

    fclose(output_file);
    printf("Saved %s\n", file_name);
}*/

void select_all(image_t *image)
{
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    image->selection.x1 = 0;
    image->selection.y1 = 0;
    image->selection.x2 = image->columns;
    image->selection.y2 = image->lines;

    printf("Selected ALL\n");
}

/*void select(image_t *image, int x1, int y1, int x2, int y2)
{
    //printf("%d %d %d %d %d %d\n", x1, y1, x2, y2, image->lines, image->columns);
    if (x1 > x2 || y1 > y2 || x1 < 0 || y1 < 0) {
        printf("Invalid set of coordinates\n");
        return;
    }
    
    image->selection.x1 = x1;
    image->selection.y1 = y1;
    image->selection.x2 = x2;
    image->selection.y2 = y2;

    printf("Selected %d %d %d %d\n", x1, y1, x2, y2);
}*/

void select(image_t *image, int x1, int y1, int x2, int y2)
{
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    // Doar verificăm dacă coordonatele sunt în ordine corectă și pozitive
    if (x1 > x2 || y1 > y2 || x1 < 0 || y1 < 0 || x2 > image->columns || y2 > image->lines) {
        printf("Invalid set of coordinates\n");
        return;
    }
    
    image->selection.x1 = x1;
    image->selection.y1 = y1;
    image->selection.x2 = x2;
    image->selection.y2 = y2;

    printf("Selected %d %d %d %d\n", x1, y1, x2, y2);
}

/*void crop(image_t *image) {
    // Verificăm dacă există o imagine încărcată
    if (!image || !image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }
    // Verificăm dacă selecția este validă
    if (image->selection.x2 <= image->selection.x1) {
        printf("Invalid selection 1\n");
        return;
    }

   de aiciif (image->selection.y2 <= image->selection.y1) {
        printf("Invalid selection 2\n");
        return;
    }

    if (image->selection.x1 < 0) {
        printf("Invalid selection 3\n");
        return;
    }

    if (image->selection.y1 < 0) {
        printf("Invalid selection 4\n");
        return;
    }

    if (image->selection.x2 > image->columns) {
        printf("Invalid selection 5\n");
        return;
    }

    if (image->selection.y2 > image->lines) {
        printf("Invalid selection 6\n");
        return;
    }pana aici


    // Calculăm dimensiunile noii imagini
    int new_lines = image->selection.y2 - image->selection.y1;
    int new_columns = image->selection.x2 - image->selection.x1;

    // Alocăm memorie pentru noua matrice de pixeli
    rgb_t **new_matrix = alloc_matrix_pixel_rgb(new_lines, new_columns);
    if (!new_matrix) {
        printf("Memory allocation failed\n");
        return;
    }

    // Copiem pixelii din selecție în noua matrice
    for (int i = 0; i < new_lines; ++i) {
        for (int j = 0; j < new_columns; ++j) {
            new_matrix[i][j] = image->matrix_pixel[i + image->selection.y1][j + image->selection.x1];
        }
    }

    // Eliberăm memoria vechii matrice
    free_matrix_rgb(image);

    // Actualizăm structura imaginii
    image->matrix_pixel = new_matrix;
    image->lines = new_lines;
    image->columns = new_columns;

    // Resetăm selecția la întreaga imagine nouă
    image->selection.x1 = 0;
    image->selection.y1 = 0;
    image->selection.x2 = new_columns;
    image->selection.y2 = new_lines;
    // Afișăm mesajul de succes
    printf("Image cropped\n");
}*/

void crop(image_t *image) {
    if (!image || !image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    // Verificăm dacă selecția depășește limitele imaginii
    /*if (image->selection.y2 > image->lines) {

        image->selection.y2 = image->lines;
        //printf("Image cropped\n");
        //return;
    }

    if (image->selection.x2 > image->columns) {

        image->selection.x2 = image->columns;
        //printf("Image cropped\n");
        //return;
    }

    if (image->selection.x1 < 0) {

        image->selection.x1 = 0;
    }

    if (image->selection.y1 < 0) {

        image->selection.y1 = 0;
    }*/

    // Calculăm dimensiunile noii imagini
    int new_lines = image->selection.y2 - image->selection.y1;
    int new_columns = image->selection.x2 - image->selection.x1;

    // Alocăm memorie pentru noua matrice de pixeli
    rgb_t **new_matrix = alloc_matrix_pixel_rgb(new_lines, new_columns);
    if (!new_matrix) {
        printf("Memory allocation failed\n");
        return;
    }

    //trebuie sa verific save pt spatii sau newline
    // Copiem pixelii din selecție în noua matrice
    for (int i = 0; i < new_lines; ++i) {
        for (int j = 0; j < new_columns; ++j) {
            new_matrix[i][j] = image->matrix_pixel[i + image->selection.y1]
                                                 [j + image->selection.x1];
        }
    }

    // Eliberăm memoria vechii matrice
    free_matrix_rgb(image);
    image->matrix_pixel = NULL;

    // Actualizăm structura imaginii
    image->matrix_pixel = new_matrix;
    image->lines = new_lines;
    image->columns = new_columns;

    // Resetăm selecția la întreaga imagine nouă
    image->selection.x1 = 0;
    image->selection.y1 = 0;
    image->selection.x2 = new_columns;
    image->selection.y2 = new_lines;

    printf("Image cropped\n");
}

/*void rotate(image_t *image, int angle)
{
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    if (image->selection.x2 - image->selection.x1 != image->selection.y2 - image->selection.y1) {
        printf("The selection must be squared");
        return;
    }

    if (angle % 90 != 0 || angle > 360 || angle < -360) {
        printf("Unsupported rotation angle");
        return;
    }

    rgb_t **rotated_matrix = alloc_matrix_pixel_rgb(image->lines, image->columns);

    if (!rotated_matrix) {
        fprintf(stderr, "Rotated matrix allocation failed\n");
        return;
    }

    if (angle == 90 || angle == -270) {
        for (int i = 0; i < image->lines; ++i) {
            for (int j = 0; j < image->columns; ++j) {
                rotated_matrix[j][image->lines - i - 1].red = image->matrix_pixel[i][j].red;
                rotated_matrix[j][image->lines - i - 1].green = image->matrix_pixel[i][j].green;
                rotated_matrix[j][image->lines - i - 1].blue = image->matrix_pixel[i][j].blue;
            }
        }
    } else if (angle == 180 || angle == -180) {
        for (int i = 0; i < image->lines; ++i) {
            for (int j = 0; j < image->columns; ++j) {
                rotated_matrix[image->lines - i - 1][image->columns - j - 1].red = image->matrix_pixel[i][j].red;
                rotated_matrix[image->lines - i - 1][image->columns - j - 1].green = image->matrix_pixel[i][j].green;
                rotated_matrix[image->lines - i - 1][image->columns - j - 1].blue= image->matrix_pixel[i][j].blue;
            }
        }
    } else if (angle == 270 || angle == -90) {
        for (int i = 0; i < image->lines; ++i) {
            for (int j = 0; j < image->columns; ++j) {
                rotated_matrix[image->columns - j - 1][i].red = image->matrix_pixel[i][j].red;
                rotated_matrix[image->columns - j - 1][i].green = image->matrix_pixel[i][j].green;
                rotated_matrix[image->columns - j - 1][i].blue= image->matrix_pixel[i][j].blue;
            }
        }
    } else if (angle == 360 || angle == -360) {
        for (int i = 0; i < image->lines; ++i) {
            for (int j = 0; j < image->columns; ++j) {
                rotated_matrix[j][i].red = image->matrix_pixel[i][j].red;
                rotated_matrix[j][i].green = image->matrix_pixel[i][j].green;
                rotated_matrix[j][i].blue= image->matrix_pixel[i][j].blue;
            }
        }
    }

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            image->matrix_pixel[i][j].red = rotated_matrix[j][i].red;
            image->matrix_pixel[i][j].green = rotated_matrix[j][i].green;
            image->matrix_pixel[i][j].blue = rotated_matrix[j][i].blue;
        }
    }

	for (int i = 0; i < image->lines; ++i) {
		free(rotated_matrix[i]);
	}
	free(rotated_matrix);

}*/

void rotate(image_t *image, int angle)
{
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    // Verificăm dacă selecția este în limitele imaginii
    if (image->selection.x1 < 0 || image->selection.y1 < 0 ||
        image->selection.x2 > image->columns || image->selection.y2 > image->lines) {
        printf("Invalid selection\n");
        return;
    }

    // Verificăm dacă selecția este pătrată
    int selection_width = image->selection.x2 - image->selection.x1;
    int selection_height = image->selection.y2 - image->selection.y1;
    
    if (selection_width != selection_height) {
        printf("The selection must be square\n");
        return;
    }

    if (angle % 90 != 0 || angle > 360 || angle < -360) {
        printf("Unsupported rotation angle\n");
        return;
    }

    rgb_t **rotated_matrix = alloc_matrix_pixel_rgb(selection_height, selection_width);
    if (!rotated_matrix) {
        printf("Memory allocation failed\n");
        return;
    }

    // Normalizăm unghiul la valori pozitive între 0 și 360
    angle = ((angle % 360) + 360) % 360;

    // Copiem mai întâi datele din selecție într-o matrice temporară
    for (int i = 0; i < selection_height; ++i) {
        for (int j = 0; j < selection_width; ++j) {
            rotated_matrix[i][j] = image->matrix_pixel[i + image->selection.y1]
                                                     [j + image->selection.x1];
        }
    }

    // Aplicăm rotația
    switch(angle) {
        case 90:
            for (int i = 0; i < selection_height; i++) {
                for (int j = 0; j < selection_width; j++) {
                    image->matrix_pixel[i + image->selection.y1][j + image->selection.x1] = 
                        rotated_matrix[selection_width - 1 - j][i];
                }
            }
            break;
        case 180:
            for (int i = 0; i < selection_height; i++) {
                for (int j = 0; j < selection_width; j++) {
                    image->matrix_pixel[i + image->selection.y1][j + image->selection.x1] = 
                        rotated_matrix[selection_height - 1 - i][selection_width - 1 - j];
                }
            }
            break;
        case 270:
            for (int i = 0; i < selection_height; i++) {
                for (int j = 0; j < selection_width; j++) {
                    image->matrix_pixel[i + image->selection.y1][j + image->selection.x1] = 
                        rotated_matrix[j][selection_height - 1 - i];
                }
            }
            break;
    }

    // Eliberăm memoria matricei temporare
    for (int i = 0; i < selection_height; i++) {
        free(rotated_matrix[i]);
    }
    free(rotated_matrix);

    printf("Rotated %d\n", angle);
}

int is_power_of_two(int n) {
    while (n %2 == 0) {
        n = n/2;
    }

    if (n == 1) {
        return 1;
    } else {
        return 0;
    }
}

void histogram(image_t *image, int max_stars, int bins) {
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    int is_gray = 0;

    switch (image->type[1]) {
    case '2' :
        is_gray = 1;
        break;
    case '5' :
        is_gray = 1;
        break;   
    default:
        break;
    }

    if (is_gray == 0) {
        printf("Black and white image needed\n");
        return;
    }

    if ( is_power_of_two(bins) == 0 || bins < 2 || bins > 255) {
        printf("Invalid set of parameters");
        return;
    }

    int histogram[MAX_HISTROGRAM_SIZE] = {0};
    int bin_size = 256 / bins, pixel;

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            pixel = (int)image->matrix_pixel[i][j].red;
            histogram[pixel / bin_size]++;
        }
    }

    int max_appearences = -1;

    for (int i = 0; i < bins; ++i) {
        if(histogram[i] > max_appearences) {
            max_appearences = histogram[i];
        }
    }

    int star_number; 

    for (int i = 0; i < bins; i++) {
        if (histogram[i] != 0) {
            star_number = (histogram[i] / max_stars) * max_appearences;
            printf("%d\t|\t", histogram[i]);
            for (int j = 0; j < star_number; ++j) {
                printf("*");
            }
        }
    }

    printf("\n");

}

void equalize(image_t *image) {
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    int is_gray = 0;

    switch (image->type[1]) {
    case '2' :
        is_gray = 1;
        break;
    case '5' :
        is_gray = 1;
        break;   
    default:
        break;
    }

    if (is_gray == 0) {
        printf("Black and white image needed\n");
        return;
    }

    int histogram[MAX_HISTROGRAM_SIZE] = {0}, pixel;

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            pixel = (int)image->matrix_pixel[i][j].red;
            histogram[pixel]++;
        }
    }

    int partial_sums[MAX_HISTROGRAM_SIZE] = {0};

    partial_sums[0] = histogram[0];
    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < i + 1; ++j) {
            partial_sums[i] = partial_sums[i] + partial_sums[j];
        }
    }

    int new_pixel_value, area = image->lines * image->columns;

    for (int i = 0; i < MAX_HISTROGRAM_SIZE; ++i) {
        new_pixel_value = my_round((double)partial_sums[i] / area * 255);
        //PUN REZULTATUL IN ACELASI VECTOR PENTRU A NU MAI ALOCA MEMORIE
        partial_sums[i] = clamp(new_pixel_value, 0, 255);
    }

    for (int i = 0; i < image->lines; ++i) {
        for (int j = 0; j < image->columns; ++j) {
            image->matrix_pixel[i][j].red = partial_sums[i];
            image->matrix_pixel[i][j].green = partial_sums[i];
            image->matrix_pixel[i][j].blue = partial_sums[i];
        }
    }

    printf("Equalization done\n");
}

double rgb_multiplication_red(image_t *image, double matrix_filter[3][3], int i, int j) {
    /*double result = 0.0;

    result = image->matrix_pixel[i][j].red * matrix_filter[2][2] + 
             image->matrix_pixel[i - 1][j - 1].red * matrix_filter[1][1] + 
             image->matrix_pixel[i - 1][j].red * matrix_filter[1][2] + 
             image->matrix_pixel[i - 1][j + 1].red * matrix_filter[1][3] + 
             image->matrix_pixel[i][j - 1].red * matrix_filter[2][1] + 
             image->matrix_pixel[i][j + 1].red * matrix_filter[2][3] + 
             image->matrix_pixel[i + 1][j - 1].red * matrix_filter[3][1] + 
             image->matrix_pixel[i + 1][j].red * matrix_filter[3][2] + 
             image->matrix_pixel[i + 1][j + 1].red * matrix_filter[3][3];
    for (int k = i - 1; k < i + 1; ++k) {
        for (int p = j - 1; p < j + 1; ++p) {
            result = result + image->matrix_pixel[k][p].red * matrix_filter[k][p];
        }
    } 
    return clamp(result, 0, 255);*/

    double result = 0.0;
    
    for (int k = -1; k <= 1; k++) {
        for (int p = -1; p <= 1; p++) {
            result += image->matrix_pixel[i + k][j + p].red * 
                     matrix_filter[k + 1][p + 1];
        }
    }
    return clamp(result, 0, 255);              
}

double rgb_multiplication_green(image_t *image, double matrix_filter[3][3], int i, int j) {
    /*double result = 0.0;

    result = image->matrix_pixel[i][j].green * matrix_filter[2][2] + 
             image->matrix_pixel[i - 1][j - 1].green * matrix_filter[1][1] + 
             image->matrix_pixel[i - 1][j].green * matrix_filter[1][2] + 
             image->matrix_pixel[i - 1][j + 1].green * matrix_filter[1][3] + 
             image->matrix_pixel[i][j - 1].green * matrix_filter[2][1] + 
             image->matrix_pixel[i][j + 1].green * matrix_filter[2][3] + 
             image->matrix_pixel[i + 1][j - 1].green * matrix_filter[3][1] + 
             image->matrix_pixel[i + 1][j].green * matrix_filter[3][2] + 
             image->matrix_pixel[i + 1][j + 1].green * matrix_filter[3][3];
    return clamp(result, 0, 255);*/

    double result = 0.0;
    
    for (int k = -1; k <= 1; k++) {
        for (int p = -1; p <= 1; p++) {
            result += image->matrix_pixel[i + k][j + p].green * 
                     matrix_filter[k + 1][p + 1];
        }
    }
    return clamp(result, 0, 255);              
}

double rgb_multiplication_blue(image_t *image, double matrix_filter[3][3], int i, int j) {
    /*double result = 0.0;

    result = image->matrix_pixel[i][j].blue * matrix_filter[2][2] + 
             image->matrix_pixel[i - 1][j - 1].blue * matrix_filter[1][1] + 
             image->matrix_pixel[i - 1][j].blue * matrix_filter[1][2] + 
             image->matrix_pixel[i - 1][j + 1].blue * matrix_filter[1][3] + 
             image->matrix_pixel[i][j - 1].blue * matrix_filter[2][1] + 
             image->matrix_pixel[i][j + 1].blue * matrix_filter[2][3] + 
             image->matrix_pixel[i + 1][j - 1].blue * matrix_filter[3][1] + 
             image->matrix_pixel[i + 1][j].blue * matrix_filter[3][2] + 
             image->matrix_pixel[i + 1][j + 1].blue * matrix_filter[3][3];
    return result;*/

    double result = 0.0;
    
    for (int k = -1; k <= 1; k++) {
        for (int p = -1; p <= 1; p++) {
            result += image->matrix_pixel[i + k][j + p].blue * 
                     matrix_filter[k + 1][p + 1];
        }
    }
    return clamp(result, 0, 255);              
}

/*void apply_kernel(image_t *image, double matrix_filter[3][3]) {
    rgb_t **matrix_kernel = alloc_matrix_pixel_rgb(image->lines, image->columns);

    if (!matrix_kernel) {
        fprintf(stderr, "Kernel matrix allocation failed\n");
        return;
    }
    
    for (int i = 1; i < image->lines - 1; ++i) {
        for (int j = 1; j < image->columns - 1; ++j) {
            matrix_kernel[i][j].red = rgb_multiplication_red(image, matrix_filter, i, j);
            matrix_kernel[i][j].green = rgb_multiplication_green(image, matrix_filter, i, j);
            matrix_kernel[i][j].blue = rgb_multiplication_blue(image, matrix_filter, i, j);
        }
    }

    for (int i = 1; i < image->lines - 1; ++i) {
        for (int j = 1; j < image->columns - 1; ++j) {
            image->matrix_pixel[i][j].red = matrix_kernel[i][j].red;
            image->matrix_pixel[i][j].green = matrix_kernel[i][j].green;
            image->matrix_pixel[i][j].blue = matrix_kernel[i][j].blue;
        }
    }

    for (int i = 0; i < image->lines; ++i) {
		free(matrix_kernel[i]);
	}
	free(matrix_kernel);
    
}*/

void apply_kernel(image_t *image, double matrix_filter[3][3]) {
    rgb_t **matrix_kernel = alloc_matrix_pixel_rgb(image->lines, image->columns);
    if (!matrix_kernel) {
        fprintf(stderr, "Kernel matrix allocation failed\n");
        return;
    }
    
    // Copiem mai întâi imaginea originală în matrix_kernel
    for (int i = 0; i < image->lines; i++) {
        for (int j = 0; j < image->columns; j++) {
            matrix_kernel[i][j].red = image->matrix_pixel[i][j].red;
            matrix_kernel[i][j].green = image->matrix_pixel[i][j].green;
            matrix_kernel[i][j].blue = image->matrix_pixel[i][j].blue;
        }
    }
    
    // Aplicăm filtrul, evitând marginile
    for (int i = 1; i < image->lines - 1; i++) {
        for (int j = 1; j < image->columns - 1; j++) {
            matrix_kernel[i][j].red = rgb_multiplication_red(image, matrix_filter, i, j);
            matrix_kernel[i][j].green = rgb_multiplication_green(image, matrix_filter, i, j);
            matrix_kernel[i][j].blue = rgb_multiplication_blue(image, matrix_filter, i, j);
        }
    }
    
    // Copiem rezultatul înapoi în imaginea originală
    for (int i = 0; i < image->lines; i++) {
        for (int j = 0; j < image->columns; j++) {
            image->matrix_pixel[i][j].red = matrix_kernel[i][j].red;
            image->matrix_pixel[i][j].green = matrix_kernel[i][j].green;
            image->matrix_pixel[i][j].blue = matrix_kernel[i][j].blue;
        }
    }

    // Eliberăm memoria
    for (int i = 0; i < image->lines; i++) {
        free(matrix_kernel[i]);
    }
    free(matrix_kernel);
}

void apply(image_t *image, char *kernel_type) {
    if(!image->matrix_pixel) {
        printf("No image loaded\n");
        return;
    }

    double edge[3][3] = {
        { -1, -1, -1},
        { -1, -8, -1},
        { -1, -1, -1}
    };

    double sharpen[3][3] = {
        { 0, -1, 0},
        { -1, 5, -1},
        { 0, -1, 0}
    };

    double box_blur[3][3] = {
        { 1.0 /9, 1.0/9, 1.0/9},
        { 1.0/9, 1.0/9, 1.0/9},
        { 1.0/9, 1.0/9, 1.0/9}
    };

    double gaussian_blur[3][3] = {
        { 1.0 /16, 2.0/9, 1.0/16},
        { 2.0/16, 4.0/16, 2.0/16},
        { 1.0/16, 2.0/9, 1.0/16}
    };

    int is_gray = 0;

    switch (image->type[1]) {
    case '2' :
        is_gray = 1;
        break;
    case '5' :
        is_gray = 1;
        break;   
    default:
        break;
    }

    if (is_gray == 1) {
        printf("Easy, Charlie Chaplin\n");
        return;
    }

    if (strcmp(kernel_type,"EDGE") == 0) {
        apply_kernel(image, edge);
        printf("APPLY EDGE done\n");
    } else if (strcmp(kernel_type,"SHARPEN") == 0) {
        apply_kernel(image, sharpen);
        printf("APPLY SHARPEN done\n");
    } else if (strcmp(kernel_type,"BLUR") == 0) {
        apply_kernel(image, box_blur);
        printf("APPLY BLUR done\n");
    } else if (strcmp(kernel_type,"GAUSSIAN_BLUR") == 0) {
        apply_kernel(image, gaussian_blur);
        printf("APPLY GAUSSIAN_BLUR done\n");
    } else {
        printf("APPLY parameter invalid\n");
    }
    



}

/*void process_command(char *command, image_t *image, int *end) {
   char *first_word, command_copy[LINE_LENGTH];

    // Ensure command is not NULL and within valid length
    if (!command || strlen(command) >= LINE_LENGTH) {
        printf("Invalid command\n");
        return;
    }

    // Copy the command safely
    strncpy(command_copy, command, LINE_LENGTH - 1);
    command_copy[LINE_LENGTH - 1] = '\0'; // Ensure null-termination

    // Tokenize the first word
    first_word = strtok(command, " ");

    // Check if first_word is valid
    if (!first_word) {
        printf("Invalid command\n");
        return;
    }

    if(strcmp(first_word, "LOAD") == 0) {
        char file_name[LINE_LENGTH];
        if (sscanf(command_copy + 5, "%s", file_name) != 1) {
            printf("Invalid command\n");
            return;
        }
        load_image(file_name, image);
    } else if (strcmp(first_word, "SAVE") == 0) {

        char file_name[LINE_LENGTH], is_ascii[LINE_LENGTH];
        if (sscanf(command_copy + 5, "%s %s", file_name, is_ascii) < 1) {
            printf("Invalid command\n");
            return;
        }
        if(strcmp(is_ascii, "ascii") == 0) {
            save_image(image, file_name, 1);
        } else {
            save_image(image, file_name, 0);
        }
    } else if (strcmp(command_copy, "SELECT ALL") == 0) {
        
        select_all(image);
    } else if (strcmp(first_word, "SELECT") == 0) {
        
        int x1, y1, x2, y2;
        if (sscanf(command_copy + 7, "%d %d %d %d", &x1, &y1, &x2, &y2) != 4) {
            printf("Invalid command\n");
            return;
        }
        select(image, x1, y1, x2, y2);
    } else if (strcmp(first_word, "ROTATE") == 0) {
        
        int angle;
        if (sscanf(command_copy + 7, "%d", &angle) != 1) {
            printf("Invalid command\n");
            return;
        }
        rotate(image, angle);

    } else if (strcmp(first_word, "HISTOGRAM") == 0) {
        
        int max_stars, bins;
        if (sscanf(command_copy + 9, "%d %d", &max_stars, &bins) != 2) {
            printf("Invalid set of parameters\n");
            return;
        }
        histogram(image, max_stars, bins);
    } else if (strcmp(first_word, "EQUALIZE") == 0) {
        
        equalize(image);
    } else if (strcmp(first_word, "APPLY") == 0) {
        
        char kernel_type[COMMAND_LENGTH];
        if (sscanf(command_copy + 6, "%s", kernel_type) != 1) {
            printf("APPLY parameter invalid\n");
            return;
        }
        apply(image, kernel_type);
    } else if (strcmp(first_word, "CROP") == 0) {
        crop(image);
        //printf("%d %d %d %d %d %d\n", image->selection.x1, image->selection.y1, image->selection.x2, image->selection.y2, image->lines, image->columns);
    } else if (strcmp(first_word, "EXIT") == 0) {
        *end = 1;
        if (!image->matrix_pixel) {
            printf("No image loaded\n");
        } else {
        free_matrix_rgb(image);
        image->matrix_pixel = NULL;
        }
        return;
    } else {
        printf("Invalid command\n");
    }
}

int main(void)
{
    int end = 0;
    image_t image = {0};
    image.matrix_pixel = NULL;
    char command_line[LINE_LENGTH];

    while(!end) {

        if(!fgets(command_line, sizeof(command_line), stdin)) {
            break;
        }
        command_line[strcspn(command_line, "\n")] = '\0';
        process_command(command_line, &image, &end);

    }

    return 0;
}*/

void process_command(char *command, image_t *image, int *end) {
    char *first_word, command_copy[LINE_LENGTH];

    // Ensure command is not NULL and within valid length
    if (!command || strlen(command) >= LINE_LENGTH) {
        printf("Invalid command\n");
        return;
    }

    // Copy the command safely
    strncpy(command_copy, command, LINE_LENGTH - 1);
    command_copy[LINE_LENGTH - 1] = '\0'; // Ensure null-termination

    // Tokenize the first word
    first_word = strtok(command, " ");

    // Check if first_word is valid
    if (!first_word) {
        printf("Invalid command\n");
        return;
    }

    // Process commands based on the first word
    if (strcmp(first_word, "LOAD") == 0) {
        char file_name[LINE_LENGTH] = {0};
        if (sscanf(command_copy + 5, "%255s", file_name) != 1) {
            printf("Invalid command\n");
            return;
        }
        load_image(file_name, image);
    } else if (strcmp(first_word, "SAVE") == 0) {
        char file_name[LINE_LENGTH] = {0}, is_ascii[LINE_LENGTH] = {0};
        if (sscanf(command_copy + 5, "%255s %49s", file_name, is_ascii) < 1) {
            printf("Invalid command\n");
            return;
        }
        save_image(image, file_name, strcmp(is_ascii, "ascii") == 0 ? 1 : 0);
    } else if (strcmp(command_copy, "SELECT ALL") == 0) {
        select_all(image);
    } else if (strcmp(first_word, "SELECT") == 0) {
        int x1, y1, x2, y2;
        if (sscanf(command_copy + 7, "%d %d %d %d", &x1, &y1, &x2, &y2) != 4) {
            printf("Invalid command\n");
            return;
        }
        select(image, x1, y1, x2, y2);
    } else if (strcmp(first_word, "ROTATE") == 0) {
        int angle;
        if (sscanf(command_copy + 7, "%d", &angle) != 1) {
            printf("Invalid command\n");
            return;
        }
        rotate(image, angle);
    } else if (strcmp(first_word, "HISTOGRAM") == 0) {
        int max_stars, bins;
        if (sscanf(command_copy + 9, "%d %d", &max_stars, &bins) != 2) {
            printf("Invalid set of parameters\n");
            return;
        }
        histogram(image, max_stars, bins);
    } else if (strcmp(first_word, "EQUALIZE") == 0) {
        equalize(image);
    } else if (strcmp(first_word, "APPLY") == 0) {
        char kernel_type[COMMAND_LENGTH] = {0};
        if (sscanf(command_copy + 6, "%49s", kernel_type) != 1) {
            printf("APPLY parameter invalid\n");
            return;
        }
        apply(image, kernel_type);
    } else if (strcmp(first_word, "CROP") == 0) {
        crop(image);
    } else if (strcmp(first_word, "EXIT") == 0) {
        *end = 1;
        if (!image->matrix_pixel) {
            printf("No image loaded\n");
        } else {
            free_matrix_rgb(image);
            image->matrix_pixel = NULL;
        }
        return;
    } else {
        printf("Invalid command\n");
    }
}

int main(void) {
    int end = 0;
    image_t image = {0};
    image.matrix_pixel = NULL;
    char command_line[LINE_LENGTH];

    while (!end) {
        if (!fgets(command_line, sizeof(command_line), stdin)) {
            break;
        }
        command_line[strcspn(command_line, "\n")] = '\0'; // Remove newline
        process_command(command_line, &image, &end);
    }

    return 0;
}
