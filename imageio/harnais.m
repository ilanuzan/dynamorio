// Harnais ImageIO (style Project Zero « Fuzzing ImageIO ») : décodage + rendu + miniature + propriétés.
#import <Foundation/Foundation.h>
#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#include <stdio.h>
#include <stdlib.h>
static const char *in_path;
__attribute__((noinline)) int run_case(void) {
  NSData *d = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:in_path]];
  if (!d || d.length == 0) return 0;
  CGImageSourceRef src = CGImageSourceCreateWithData((__bridge CFDataRef)d, NULL);
  if (!src) return 0;
  size_t n = CGImageSourceGetCount(src); if (n > 4) n = 4;
  for (size_t i = 0; i < n; i++) {
    CFDictionaryRef props = CGImageSourceCopyPropertiesAtIndex(src, i, NULL); if (props) CFRelease(props);
    CGImageRef img = CGImageSourceCreateImageAtIndex(src, i, NULL);
    if (img) {
      size_t w = CGImageGetWidth(img), h = CGImageGetHeight(img);
      if (w && h && w <= 2048 && h <= 2048) {
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef ctx = CGBitmapContextCreate(NULL, w, h, 8, 0, cs, kCGImageAlphaPremultipliedLast);
        if (ctx) { CGContextDrawImage(ctx, CGRectMake(0, 0, w, h), img); CGContextRelease(ctx); }
        CGColorSpaceRelease(cs);
      }
      CGImageRelease(img);
    }
    NSDictionary *o = @{(id)kCGImageSourceCreateThumbnailFromImageAlways: @YES, (id)kCGImageSourceThumbnailMaxPixelSize: @256, (id)kCGImageSourceCreateThumbnailWithTransform: @YES};
    CGImageRef th = CGImageSourceCreateThumbnailAtIndex(src, i, (__bridge CFDictionaryRef)o);
    if (th) CGImageRelease(th);
  }
  CFRelease(src);
  return 0;
}
int main(int argc, char **argv) {
  if (argc < 2) { fprintf(stderr, "usage: %s fichier\n", argv[0]); return 1; }
  in_path = argv[1];
  if (getenv("LISTE_FORMATS")) { NSArray *t = (__bridge_transfer NSArray *)CGImageSourceCopyTypeIdentifiers(); for (NSString *s in t) printf("%s\n", s.UTF8String); return 0; }
  @autoreleasepool { run_case(); }
  return 0;
}
