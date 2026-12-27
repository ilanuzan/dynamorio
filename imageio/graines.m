// Génère une graine par format d'écriture connu d'ImageIO à partir d'une petite image, + GIF animé.
#import <Foundation/Foundation.h>
#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
int main(int argc, char **argv) {
  NSString *out = argc > 1 ? [NSString stringWithUTF8String:argv[1]] : @"seeds";
  [[NSFileManager defaultManager] createDirectoryAtPath:out withIntermediateDirectories:YES attributes:nil error:nil];
  CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
  CGContextRef ctx = CGBitmapContextCreate(NULL, 48, 32, 8, 0, cs, kCGImageAlphaPremultipliedLast);
  for (int y = 0; y < 32; y++) for (int x = 0; x < 48; x++) { CGContextSetRGBFillColor(ctx, x/48.0, y/32.0, (x^y)&1, (x+y)%7 ? 1 : 0.5); CGContextFillRect(ctx, CGRectMake(x, y, 1, 1)); }
  CGImageRef img = CGBitmapContextCreateImage(ctx);
  NSArray *types = (__bridge_transfer NSArray *)CGImageDestinationCopyTypeIdentifiers();
  int n = 0;
  for (NSString *t in types) {
    UTType *ut = [UTType typeWithIdentifier:t]; NSString *ext = ut.preferredFilenameExtension ?: [[t componentsSeparatedByString:@"."] lastObject];
    NSString *p = [out stringByAppendingPathComponent:[NSString stringWithFormat:@"g_%@.%@", [t stringByReplacingOccurrencesOfString:@"." withString:@"_"], ext]];
    CGImageDestinationRef dst = CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:p], (__bridge CFStringRef)t, 1, NULL);
    if (!dst) continue;
    CGImageDestinationAddImage(dst, img, (__bridge CFDictionaryRef)@{(id)kCGImageDestinationLossyCompressionQuality: @0.7});
    if (CGImageDestinationFinalize(dst)) n++; CFRelease(dst);
  }
  NSString *p = [out stringByAppendingPathComponent:@"g_anim.gif"];
  CGImageDestinationRef dst = CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:p], (__bridge CFStringRef)@"com.compuserve.gif", 3, NULL);
  if (dst) { for (int i = 0; i < 3; i++) CGImageDestinationAddImage(dst, img, (__bridge CFDictionaryRef)@{(id)kCGImagePropertyGIFDictionary: @{(id)kCGImagePropertyGIFDelayTime: @0.1}}); CGImageDestinationFinalize(dst); CFRelease(dst); n++; }
  printf("%d graines (%lu types d'écriture)\n", n, (unsigned long)types.count);
  return 0;
}
