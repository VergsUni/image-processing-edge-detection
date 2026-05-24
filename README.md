# Image Processing – Edge Detection

Academic project developed for the **Operating Systems** course at the [University of Pavia](https://web.unipv.it/).

## Overview

This project implements **edge detection** on grayscale images via 2D convolution with a customizable kernel. The convolution algorithm is parallelized using **OpenMP**, exploiting multi-core CPU architectures to reduce processing time.

The full pipeline consists of three stages:

```
Image (JPG)  →  [Pre-processing: MATLAB]  →  Matrix (.txt)
Matrix (.txt) →  [Image Processing: C + OpenMP]  →  Result matrix (.txt)
Result (.txt) →  [Post-processing: MATLAB]  →  Processed image (JPG)
```

## Repository Structure

```
├── 01-Pre_post_processing/     # MATLAB Live Script + example input images
├── 02-Result_pre_processing/   # Input matrices (.txt) ready to use without MATLAB
├── 03-ImageProcessing_exe/
│   ├── Source_Code/            # ANSI C source files
│   └── ImageProcessing.exe     # Pre-compiled executable (Windows, Visual Studio 2022)
├── 04-Result_ImageProcessing/  # Output matrices (.txt) from the C program
├── 05-Result_post_processing/  # Final processed images (.jpg)
├── ImageProcessing/            # Visual Studio 2022 project
├── ImageProcessing.bat         # Batch script to run all three examples
└── README_ImageProcessing.pdf  # Full usage guide (Italian)
```

## Source Code

The C program is structured into three modules:

| File | Description |
|------|-------------|
| `src.c` | Entry point – argument parsing, timing, orchestration |
| `ImgFun.c / .h` | Image processing logic: `addFrame`, `convoluzione`, `deleteFrame`, `imageProcessing` |
| `IOFun.c / .h` | File I/O: `loadFile`, `writeFile`, `printValues` |
| `myStructStd.h` | Shared struct definition (`dati`: rows, cols, pixel array) |

### Parallelization with OpenMP

Two sections of the algorithm are parallelized with `#pragma omp parallel for`:
- Initialization of the output matrix to zero
- The outer loop of the 2D convolution

```c
#pragma omp parallel for private(i, j, k, z) shared(img, kernel, res)
for (i = 0; i < img->righe - 2; i++) {
    for (j = 0; j < img->colonne - 2; j++) {
        // kernel convolution
    }
}
```

Execution time is measured with `omp_get_wtime()` and printed to stdout.

## How to Run

### Requirements
- **Windows** (the pre-compiled `.exe` targets Windows x64)
- **MATLAB** (optional – pre-computed input/output files are provided)

### Steps

**1. Pre-processing** *(skip if MATLAB is not available)*

Open `01-Pre_post_processing/Pre_post_processing.mlx` in MATLAB and run the **first section** to generate:
- a `.txt` file containing the image dimensions and pixel matrix
- a `.txt` file containing the convolution kernel

Pre-computed results for all three example images are already available in `02-Result_pre_processing/`, so this step can be skipped if MATLAB is not installed.

**2. Image Processing**

The executable in `03-ImageProcessing_exe/` is already compiled with Visual Studio 2022 (Windows x64). Open a Windows command prompt (`cmd.exe`) in that directory and run:

```bat
ImageProcessing.exe ..\02-Result_pre_processing\imgToDetect_1.txt ..\02-Result_pre_processing\kernel.txt ..\04-Result_ImageProcessing\result_1.txt
```

Arguments:
1. Path to the input image matrix (`.txt`)
2. Path to the convolution kernel (`.txt`)
3. Path for the output result (`.txt`)

Or use the provided batch script from the project root:

```bat
ImageProcessing.bat
```

**3. Post-processing** *(skip if MATLAB is not available)*

Run the **second section** of the MATLAB Live Script (`01-Pre_post_processing/Pre_post_processing.mlx`) to reconstruct the processed image from the result matrix. Pre-computed results for all three examples are available in `05-Result_post_processing/`.

## Results

The algorithm highlights the edges of each object in the image by emphasizing pixel intensity gradients. Below is an example using a photo of the Milan Cathedral (Duomo di Milano).

| Original | Edge Detection |
|----------|---------------|
| ![Duomo di Milano](01-Pre_post_processing/licensed-image.jpg) | ![Edge detection result](05-Result_post_processing/result_1.jpg) |

Three sample images are included in the repository (Duomo di Milano, Colosseum, sports car), each with its pre-computed input matrix, result matrix, and final processed image.

## Tech Stack

- **Language:** ANSI C
- **Parallelism:** OpenMP
- **Compiler:** MSVC (Visual Studio 2022)
- **Pre/Post processing:** MATLAB Live Script

## Course Info

- **University:** Università degli Studi di Pavia
- **Course:** Sistemi Operativi (Operating Systems)
- **Year:** 2021/2022
