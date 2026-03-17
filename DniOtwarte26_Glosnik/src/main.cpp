#include <Arduino.h>
#include <BluetoothAudio.h>
#include <PWMAudio.h>

constexpr uint8_t BUZZER_PIN = 26;

PWMAudio pwm(BUZZER_PIN);
A2DPSink a2dp;

volatile A2DPSink::PlaybackStatus playbackStatus = A2DPSink::STOPPED;

void onVolume(void *param, int pct) {
	(void)param;
	//Serial.printf("Volume: %d%%\n", pct);
}

void onConnect(void *param, bool connected) {
	(void)param;
	if (connected) {
		//Serial.printf("Connected: %s\n", bd_addr_to_str(a2dp.getSourceAddress()));
	} else {
		//Serial.println("Disconnected");
	}
}

void onPlaybackStatus(void *param, A2DPSink::PlaybackStatus status) {
	(void)param;
	playbackStatus = status;
}

void setup() {
	//Serial.begin(115200);
	delay(50);
	//set_sys_clock_khz(250000, true);
	delay(50);
	
	//Serial.println("Bluetooth speaker starting...");
	//Serial.println("Pair phone with: PicoW Buzzer");
	//pwm.setPWMFrequency
	pwm.setFrequency(12000);

	a2dp.setName("PicoW Buzzer");
	a2dp.setConsumer(new BluetoothAudioConsumerPWM(pwm));
	a2dp.onVolume(onVolume);
	a2dp.onConnect(onConnect);
	a2dp.onPlaybackStatus(onPlaybackStatus);
	a2dp.begin();
}

void loop() {
	if (BOOTSEL) {
		if (playbackStatus == A2DPSink::PAUSED) {
			a2dp.play();
		} else if (playbackStatus == A2DPSink::PLAYING) {
			a2dp.pause();
		}
		while (BOOTSEL) {
			delay(10);
		}
	}

	delay(20);
}