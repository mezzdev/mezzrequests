/*
This tool is provided for educational and research purposes only.
The author is not responsible for any misuse, damage, or illegal activity caused by this tool.
Users are solely responsible for how they use this software.
Any actions performed using this tool are entirely at their own risk.
By using this tool, you agree to comply with all applicable laws and regulations.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <curl/curl.h>

void logo(void) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(console, &info);
    int width = info.srWindow.Right - info.srWindow.Left + 1;



    char    *lines[] = {
        "--------------------------",
        "   ____ ___  ___  ________",
        "  / __ `__ \\/ _ \\/_  /_  /",
        " / / / / / /  __/ / /_/ /_",
        "/_/ /_/ /_/\\___/ /___/___/",
        "                          ",
        "-------------------------"
    };

    for (int i = 0; i < 7; i++) {
        int spaces = (width - strlen(lines[i])) / 2;
        if (spaces < 0) spaces = 0;
        printf("%*s%s\n", spaces, "", lines[i]);
    }
}

long GET(const char *url) {
    CURL *curl = curl_easy_init();
    CURLcode    result;
    long    status = 0;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);

        result = curl_easy_perform(curl);

        if (result == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
        }

        curl_easy_cleanup(curl);
    }

    return status;
}

long POST(const char* url) {
    CURL *curl = curl_easy_init();
    CURLcode result;
    long    status = 0;

    char    content_type[128];
    char    user_agent[256];
    char    accept[128];
    char    data[5000];

    if (curl == NULL) {
        return -1;
    }

    printf("\nContent-Type : \n");
    printf("1. application/x-www-form-urlencoded\n");
    printf("2. application/json\n");
    printf("3. text/plain\n");

    int choice;
    printf("> ");
    scanf("%d", &choice);
    getchar();

    switch (choice) {
        case 1:
            strcpy(content_type, "application/x-www-form-urlencoded");
            break;
        case 2:
            strcpy(content_type, "application/json");
            break;
        case 3:
            strcpy(content_type, "text/plain");
            break;
        default:
            printf("Invalid choice.\n");
            curl_easy_cleanup(curl);
            return -1;
    }

    printf("\nUser-Agent : ");
    fgets(user_agent, sizeof(user_agent), stdin);
    user_agent[strcspn(user_agent, "\n")] = '\0';


    printf("Data of the requests: ");
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = '\0';

    struct curl_slist *headers = NULL;

    char header[256];

    snprintf(header, sizeof(header), "Content-Type: %s", content_type);
    headers = curl_slist_append(headers, header);

    snprintf(header, sizeof(header), "Accept: %s", accept);
    headers = curl_slist_append(headers, header);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, user_agent);

    result = curl_easy_perform(curl);

    if (result == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
        printf("\nStatus: %ld\n", status);
    } else {
        printf("Error: %s\n", curl_easy_strerror(result));
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return status;
}

long OPTIONS(const char* url) {
    CURL *curl = curl_easy_init();
    CURLcode result;
    long status = 0;

    if (curl == NULL) {
        return -1;
    }

    struct curl_slist *headers = NULL;

    headers = curl_slist_append(headers, "Accept: */*");

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "OPTIONS");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    result = curl_easy_perform(curl);

    if (result == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
        printf("\nStatus: %ld\n", status);
    } else {
        printf("Error: %s\n", curl_easy_strerror(result));
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return status;
}

void restart(void) {
    char input;

    printf("\nPress 'r' to restart or '0' to exit : ");

    while (1) {
        scanf(" %c", &input);

        if (input == 'r' || input == 'R') {
            return;
        }
        else if (input == '0') {
            exit(EXIT_SUCCESS);
        }
    }
}

int main() {
    char   url[200];
    int    choice;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    system("cls");
    logo();

    printf("\nURL : ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = '\0';

    while (1) {
        system("cls");
        logo();

        printf("\n");
        printf("Target : %s\n", url);
        printf("\n[1] GET\n");
        printf("\n[2] POST\n");
        printf("\n[3] OPTIONS\n");
        printf("\n[0] Exit\n");
        printf("\n> ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (choice == 1) {
            printf("\n[!] GET\n\n");
            long   status = GET(url);
            printf("\nStatus : %ld\n", status);
        }
        else if (choice == 2) {
            printf("\n[!] POST\n\n");
            long   status = POST(url);
            printf("\nStatus : %ld\n", status);
        }
        else if (choice == 3) {
            printf("\n[!] OPTIONS\n\n");
            long   status = OPTIONS(url);
            printf("\nStatus : %ld\n", status);
        }
        else if (choice == 0) {
            break;
        }
        else {
            continue;
        }

        restart();
    }

    curl_global_cleanup();

    return EXIT_SUCCESS;
}