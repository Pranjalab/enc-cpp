#include "../include/secret_manager.h"
#include <glib.h>
#include <libsecret-1/libsecret/secret.h>
#include <filesystem>
namespace fs = std::filesystem;

static const SecretSchema enc_schema = {
    "enc-context",
    SECRET_SCHEMA_NONE,
    {
        { "key", SECRET_SCHEMA_ATTRIBUTE_STRING },
        { nullptr, static_cast<SecretSchemaAttributeType>(0) }
    }
};

#define ENC_SCHEMA "enc-context"
#define ENC_KEY_NAME "enc-home-dir"

bool SecretManager::storeHomeDir(const std::string& path) {
    GError* error = nullptr;

    gboolean result = secret_password_store_sync(
        &enc_schema,
        SECRET_COLLECTION_DEFAULT,
        "ENC_HOME_DIR",
        path.c_str(),
        nullptr,
        &error,
        "key", ENC_KEY_NAME,
        nullptr
    );

    if (error) {
        g_printerr("Error storing secret: %s\n", error->message);
        g_error_free(error);
        return false;
    }
    return result;
}

bool SecretManager::getHomeDir(std::string& outPath) {
    GError* error = nullptr;

    gchar* password = secret_password_lookup_sync(
        &enc_schema,
        nullptr,
        &error,
        "key", ENC_KEY_NAME,
        nullptr
    );

    if (error) {
        g_printerr("Error retrieving secret: %s\n", error->message);
        g_error_free(error);
        return false;
    }

    if (!password) {
        return false;
    }

    outPath = password;
    secret_password_free(password);
    return true;
}

bool SecretManager::deleteHomeDir() {
    GError* error = nullptr;

    gboolean result = secret_password_clear_sync(
        &enc_schema,
        nullptr,
        &error,
        "key", ENC_KEY_NAME,
        nullptr
    );

    if (error) {
        g_printerr("Error deleting secret: %s\n", error->message);
        g_error_free(error);
        return false;
    }

    return result;
}

