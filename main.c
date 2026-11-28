#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <leptonica/allheaders.h>

typedef struct Point Point;
struct Point
{
    int r;
    int g;
    int b;
    int cluster;
};

double distance(Point p1, Point p2)
{
    return sqrt(pow(p1.r - p2.r, 2) + pow(p1.g - p2.g, 2) + pow(p1.b - p2.b, 2));
}

void K_Means(int k, PIX *myImage)
{   
    if (k <= 0)
    {
        return;
    }
    
    int w = pixGetWidth(myImage);
    int h = pixGetHeight(myImage);

    Point **mat = malloc(sizeof(Point*) * h);
    for (int i = 0; i < h; i++)
    {
        mat[i] = malloc(sizeof(Point) * w);
    }

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            pixGetRGBPixel(myImage, j, i, &mat[i][j].r, &mat[i][j].g, &mat[i][j].b);
        }
    }

    // Here, we are going to choose the centers randomly in the beginning
    int cpt = k;
    Point *centers = malloc(sizeof(Point) * k);
    Point *lastcenters = malloc(sizeof(Point) * k);
    int index = 0;

    while (cpt)
    {
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;

        int exists = 0;

        for (int i = 0; i < index; i++)
        {
            if (centers[i].r == r && centers[i].g == g && centers[i].b == b)
            {
                exists = 1;
                break;
            }
        }
        
        if (!exists)
        {
            centers[index].r = r;
            centers[index].g = g;
            centers[index].b = b;
            lastcenters[index].r = r;
            lastcenters[index].g = g;
            lastcenters[index].b = b;
            index++;
            cpt--;
        }
    }
    
    while (1)
    {
        // Choosing the cluster for each image

        for (int i = 0; i < h; i++)
        {
            for (int j = 0; j < w; j++)
            {
                double min = distance(mat[i][j], centers[0]);
                mat[i][j].cluster = 0;

                double dis;
                for (int l = 1; l < k; l++)
                {
                    dis = distance(mat[i][j], centers[l]);
                    if (dis < min)
                    {
                        min = dis;
                        mat[i][j].cluster = l;
                    }
                }
                
            }
            
        }
        
        // Calculate the new clusters centers, using the cluster field as the total number of points in that cluster 
        for (int i = 0; i < k; i++)
        {
            centers[i].r = 0;
            centers[i].g = 0;
            centers[i].b = 0;
            centers[i].cluster = 0;
        }
        

        for (int i = 0; i < h; i++)
        {
            for (int j = 0; j < w; j++)
            {
                centers[mat[i][j].cluster].cluster += 1;
                centers[mat[i][j].cluster].r += mat[i][j].r;
                centers[mat[i][j].cluster].g += mat[i][j].g;
                centers[mat[i][j].cluster].b += mat[i][j].b;
            }
        }
        
        for (int i = 0; i < k; i++)
        {
            if (centers[i].cluster)
            {
                centers[i].r = centers[i].r / centers[i].cluster;
                centers[i].g = centers[i].g / centers[i].cluster;
                centers[i].b = centers[i].b / centers[i].cluster;
            }
        }
        
        // We verify if the centers has changed
        int same = 1;

        for (int i = 0; i < k; i++)
        {
            if (centers[i].r != lastcenters[i].r || centers[i].g != lastcenters[i].g || centers[i].b != lastcenters[i].b)
            {
                same = 0;
            }
            
        }
        
        if (same)
        {
            break;
        }

        for (int i = 0; i < k; i++)
        {
            lastcenters[i] = centers[i];
        }
        
    }

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            mat[i][j].r = centers[mat[i][j].cluster].r;
            mat[i][j].g = centers[mat[i][j].cluster].g;
            mat[i][j].b = centers[mat[i][j].cluster].b;
        }
        
    }
    
    
    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            pixSetRGBPixel(myImage, j, i, mat[i][j].r, mat[i][j].g, mat[i][j].b);
        }
        
    }

    for (int i = 0; i < h; i++) 
    {
        free(mat[i]);
    }
    
    free(mat);
    free(centers);
    free(lastcenters);
}

int main(int argc, char *argv[])
{
    srand(time(NULL));

    if (argc < 4)
    {
        printf("Usage ./prog <number of repeats> <source image name> <output dir>\n");
        return EXIT_FAILURE;
    }
    
    int n = atoi(argv[1]);

    char filename[100];

    for (int i = n; i > 0; i--)
    {
        PIX *image = pixRead(argv[2]);
        if (image == NULL)
        {
            perror("Image Not Found\n");
            return EXIT_FAILURE;
        }

        PIX *rgb = pixConvertTo32(image);
        
        K_Means(i, rgb);
        sprintf(filename, "%s/Ouput_%d.%s", argv[3], i, getFormatExtension(pixGetInputFormat(image)));
        pixWrite(filename, rgb, IFF_DEFAULT);
        pixDestroy(&image);

        printf("Image number %d generated\n", i);
    }

    return EXIT_SUCCESS;
}