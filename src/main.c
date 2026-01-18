#define MINIAUDIO_IMPLEMENTATION
#define LEN_BAR 40
#define CYAN  "\033[1;36m"
#include "../libs/miniaudio.h"
#include <stdio.h>

void print_time(float seconds) {
    int m = (int)seconds / 60;
    int s = (int)seconds % 60;
    printf("%02d:%02d", m, s);
}

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    ma_uint64 framesRead;
    
    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, &framesRead);
    
    (void)pInput;
}

int main(int argc, char *argv[]) {
  printf(
    CYAN
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣴⣶⠾⠿⠿⠯⣷⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣼⣾⠛⠁⠀⠀⠀⠀⠀⠀⠈⢻⣦⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣾⠿⠁⠀⠀⠀⢀⣤⣾⣟⣛⣛⣶⣬⣿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣾⠟⠃⠀⠀⠀⠀⠀⣾⣿⠟⠉⠉⠉⠉⠛⠿⠟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⡟⠋⠀⠀⠀⠀⠀⠀⠀⣿⡏⣤⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⠀⠀⣠⡿⠛⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣷⡍⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣤⣤⣤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n"
        "⠀⠀⠀⠀⠀⣠⣼⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠷⣤⣤⣠⣤⣤⡤⡶⣶⢿⠟⠹⠿⠄⣿⣿⠏⠀⣀⣤⡦⠀⠀⠀⠀⣀⡄\n"
        "⢀⣄⣠⣶⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠓⠚⠋⠉⠀⠀⠀⠀⠀⠀⠈⠛⡛⡻⠿⠿⠙⠓⢒⣺⡿⠋⠁\n"
        "⠉⠉⠉⠛⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠁⠀\n"
        "__      ____ ___   _____ \n"
        "\\ \\ /\\ / / _` \\ \\ / / _ \\ \n"
        " \\ V  V / (_| |\\ V /  __/ \n"
        "  \\_/\\_/ \\__,_| \\_/ \\___| by Trys\n"
    );
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return -1;
    }

    ma_decoder decoder;
    ma_device device;
    ma_device_config deviceConfig;

    if (ma_decoder_init_file(argv[1], NULL, &decoder) != MA_SUCCESS) {
        printf("ERROR : unable to read file\n");
        return -1;
    }
    ma_uint64 totalFrames = 0;
    ma_decoder_get_length_in_pcm_frames(&decoder, &totalFrames);
    float totalSeconds = (float)totalFrames / decoder.outputSampleRate;

    deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format   = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate        = decoder.outputSampleRate;
    deviceConfig.dataCallback      = data_callback;
    deviceConfig.pUserData         = &decoder;

    if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
        printf("ERROR: Unable to start sound card.\n");
        ma_decoder_uninit(&decoder);
        return -1;
    }

    if (ma_device_start(&device) != MA_SUCCESS) {
        printf("ERROR: Unable to read file.\n");
        ma_device_uninit(&device);
        ma_decoder_uninit(&decoder);
        return -1;
    }

    while (ma_device_is_started(&device)) {
        
        ma_uint64 currentFrame;
        ma_decoder_get_cursor_in_pcm_frames(&decoder, &currentFrame);

        float currentSeconds = (float)currentFrame / decoder.outputSampleRate;

        if (currentFrame >= totalFrames) {
            break;
        }

        int progress_bar = currentSeconds/totalSeconds*LEN_BAR;
        printf("\r");
        for(size_t i = 0; i<progress_bar; i++)
        {
          printf("█");
        }
        for(size_t i = 0; i<LEN_BAR-progress_bar; i++)
        {
          printf("░");
        }

        printf(" [");
        print_time(currentSeconds);
        printf(" / ");
        print_time(totalSeconds);
        printf("]");
        
        fflush(stdout);

        ma_sleep(100);
    }
    printf("\n");
    ma_device_uninit(&device);
    ma_decoder_uninit(&decoder);

    return 0;
}
