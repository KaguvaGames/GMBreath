// macOS and iOS: the player's permission, and (iOS) recording beside the game's own sound
#import <AVFoundation/AVFoundation.h>
#include <TargetConditionals.h>
#include "br_host.h"

namespace breath
{

static bool explained() { return [[NSBundle mainBundle] objectForInfoDictionaryKey:@"NSMicrophoneUsageDescription"] != nil; }

int platformPermission()
{
    switch ([AVCaptureDevice authorizationStatusForMediaType:AVMediaTypeAudio])
    {
    case AVAuthorizationStatusAuthorized: return kGranted;
    case AVAuthorizationStatusNotDetermined: return kUnknown;
    default: return kDenied;
    }
}

void platformRequestPermission(std::function<void(bool)> done)
{
    if (!explained()) // the system ends a game that asks without it
    {
        NSLog(@"GMBreath: the game's Info.plist has no NSMicrophoneUsageDescription, see README.md");
        done(false);
        return;
    }
    auto* kept = new std::function<void(bool)>(std::move(done));
    [AVCaptureDevice requestAccessForMediaType:AVMediaTypeAudio completionHandler:^(BOOL granted) {
        (*kept)(granted);
        delete kept;
    }];
}

void platformSession(bool on)
{
#if TARGET_OS_IOS
    static NSString* before = nil;
    static AVAudioSessionCategoryOptions options = 0;
    AVAudioSession* s = [AVAudioSession sharedInstance];
    if (on && ![s.category isEqualToString:AVAudioSessionCategoryPlayAndRecord])
    {
        before = [s.category copy];
        options = s.categoryOptions;
        NSError* e = nil;
        [s setCategory:AVAudioSessionCategoryPlayAndRecord
                  mode:AVAudioSessionModeMeasurement // no gain control or noise reduction: in Default mode a real iPhone 13 missed every blow and every second clap (2026-12-22)
               options:AVAudioSessionCategoryOptionMixWithOthers | AVAudioSessionCategoryOptionDefaultToSpeaker | AVAudioSessionCategoryOptionAllowBluetoothA2DP
                 error:&e];
        [s setPreferredSampleRate:48000 error:nil];
        [s setActive:YES error:&e];
        if (e)
            NSLog(@"GMBreath: audio session: %@", e);
    }
    else if (!on && before)
    {
        [s setCategory:before withOptions:options error:nil];
        before = nil;
    }
#else
    (void)on;
#endif
}

} // namespace breath
