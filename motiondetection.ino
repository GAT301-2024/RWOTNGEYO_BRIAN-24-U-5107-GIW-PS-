#include <WiFi.h>
#include <ESP_Mail_Client.h> 

// ---- WiFi Credentials ----
const char* ssid = "IPHONE";
const char* password = "Brayanz91.";

// ---- Email Settings ----
#define SMTP_HOST "smtp.gmail.com" // Gmail SMTP server
#define SMTP_PORT 465               // SSL port

const char* AUTHOR_EMAIL    = "your_email@gmail.com";
const char* AUTHOR_PASSWORD = "your_app_password"; // Use app-specific password
const char* RECIPIENT_EMAIL = "rwotngeyobrian7email@gmail.com";

// ---- PIR & Buzzer Pins ----
#define PIR_PIN 14
#define BUZZER_PIN 26

SMTPSession smtp;

void smtpCallback(SMTP_Status status);

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);



  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.println(WiFi.localIP());
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);

  if (motionDetected == HIGH) {
    Serial.println("Motion detected! Alarm triggered.");
    digitalWrite(BUZZER_PIN, HIGH);
    sendEmail();  // Send email alert
    delay(5000);  // Wait to avoid multiple rapid emails
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(100);
}

void sendEmail() {
  smtp.debug(1);
  smtp.callback(smtpCallback);

  Session_Config config;
  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;
  config.login.email = AUTHOR_EMAIL;
  config.login.password = AUTHOR_PASSWORD;
  config.login.user_domain = "";

  SMTP_Message message;
  message.sender.name = "ESP32 Security System";
  message.sender.email = AUTHOR_EMAIL;
  message.subject = "Motion Detected!";
  message.addRecipient("Home Owner", RECIPIENT_EMAIL);
  message.text.content = "Alert! Motion has been detected in your home.";

  if (!smtp.connect(&config)) {
    Serial.println("Failed to connect to SMTP server!");
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Error sending email: " + smtp.errorReason());
  }
}

void smtpCallback(SMTP_Status status) {
  Serial.println(status.info());

  if (status.success()) {
    Serial.println("Email sent successfully!");
  }
}
