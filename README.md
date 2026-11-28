# Image Color Quantization with K-Means

A small C program that performs **color quantization** on images using the **K-Means clustering algorithm**. It reads an input image, groups its pixels into *k* color clusters, and replaces each pixel with the average color of its cluster — producing a posterized / palette-reduced version of the image.

The program generates a whole series of quantized images at once, one for each value of *k* from the given maximum down to 1.

## Features

- True color (RGB) K-Means clustering in 3D color space
- Distance metric: Euclidean distance over the (R, G, B) channels
- Automatic convergence detection (stops when cluster centers stop moving)
- Handles empty clusters gracefully (centers are left untouched)
- Batch mode: produces *N* output images in a single run
- Uses [Leptonica](http://www.leptonica.org/) for image I/O, supporting any format Leptonica can read/write (PNG, JPEG, TIFF, BMP, …)

## How It Works

1. The image is loaded and converted to 32-bit RGB.
2. Every pixel is stored in a 2D array of `Point` structures (`r`, `g`, `b`, `cluster`).
3. *k* initial cluster centers are chosen **at random** (with duplicate rejection).
4. The classic K-Means loop runs until convergence:
   - **Assignment step** — each pixel is assigned to the nearest center.
   - **Update step** — each center is moved to the mean of the pixels assigned to it.
   - **Convergence check** — if the centers didn't move (integer truncation aside), the loop stops.
5. Each pixel is overwritten with the final color of its cluster center.
6. The result is written to disk and the image is freed.

## Dependencies

- A C compiler (`gcc`, `clang`, …)
- [Leptonica](http://www.leptonica.org/) development headers and libraries (`leptonica/allheaders.h`, `libleptonica`)

### Installing Leptonica

Debian / Ubuntu:
```bash
sudo apt install libleptonica-dev
```

Fedora:
```bash
sudo dnf install leptonica-devel
```

macOS (Homebrew):
```bash
brew install leptonica
```

## Building

```bash
gcc main.c -o prog -lm $(pkg-config --cflags --libs lept)
```

## Usage

```bash
./prog <number_of_repeats> <source_image> <output_dir>
```

| Argument | Description |
|----------|-------------|
| `number_of_repeats` | Maximum number of colors *k*. The program produces one image for every *k* from this value down to 1. |
| `source_image`      | Path to the input image. |
| `output_dir`        | Directory where the generated images are written (must already exist). |

### Example

```bash
mkdir -p out
./prog 8 photo.jpg out
```

This produces:

```
out/Ouput_8.jpg
out/Ouput_7.jpg
out/Ouput_6.jpg
out/Ouput_5.jpg
out/Ouput_4.jpg
out/Ouput_3.jpg
out/Ouput_2.jpg
out/Ouput_1.jpg
```

Each file corresponds to the image quantized to *k* colors — useful for visually comparing the effect of different palette sizes.

## Notes & Limitations

- **Random initialization.** Because centers are seeded randomly (`srand(time(NULL))`), results can vary between runs. A k-means++ initialization would be more stable but is not implemented.
- **Non-deterministic tie-breaking** when two centers are equidistant from a pixel.
- The convergence check compares integer-truncated channel averages; this is fine in practice but means "convergence" is defined on the 0–255 integer grid.
- **Output filename typo.** Files are written as `Ouput_<k>.<ext>` (note the missing `t`). Keep this in mind when scripting around the tool.
- The center-selection loop uses pure rejection sampling over the RGB cube — extremely slow / effectively infinite if *k* approaches 16,777,216. Keep *k* small (typically ≤ 64).
- Memory use grows linearly with image size (one `Point` per pixel).

## Project Structure

```
.
├── main.c      # Entire program (image I/O + K-Means + CLI)
└── README.md
```

## Special Thanks

A big thank you to **[Hamza HATTAB](https://github.com/Hamza-HATTAB)** for the help, feedback, and inspiration that helped shape this project. 