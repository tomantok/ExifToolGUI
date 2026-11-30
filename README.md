# ExifToolGUI

ExifToolGUI is a deliberately small desktop interface for the [`exiftool`](https://exiftool.org/) command-line program. Give it one image path and it displays every metadata tag ExifTool reports in a sortable, searchable table.

## Features

- Paste a file path or choose an image through the file picker.
- Reads one image at a time — no folders, batch queues, or destructive actions.
- Shows metadata as **Group**, **Tag**, and **Value**.
- Filter across all three columns, sort columns, and copy a selected value with `Ctrl+C` or by double-clicking a row.
- Runs ExifTool in the background so the window remains responsive.
- The Debian package registers ExifToolGUI as a handler for image files, so Ubuntu's
  Files (Nautilus) and Xubuntu's Thunar show it in their **Open With** menus.
  It also detects Kubuntu (Dolphin) or Lubuntu (PCManFM-Qt) at install time and
  adds a dedicated **View EXIF metadata** right-click action.

## Requirements

ExifTool installed and available as `exiftool` on your `PATH`

```bash
sudo apt install -y libimage-exiftool-perl
```

## Build and run

```bash
make build
./build/exiftoolgui
```

## How it works

ExifToolGUI invokes:

```bash
exiftool -G1 -s -a -json /path/to/image
```

It only reads metadata. It never writes or changes the selected image.
