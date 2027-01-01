#include <gtest/gtest.h>
#include <src/crypto.h>

TEST(HostCertificate, GeneratedPemRoundTripsWithMatchingIdentity) {
  const auto credentials = crypto::gen_creds("Apollo test host", 2048);
  auto cert = crypto::x509(credentials.x509);
  auto key = crypto::pkey(credentials.pkey);
  ASSERT_NE(cert.get(), nullptr);
  ASSERT_NE(key.get(), nullptr);
  EXPECT_EQ(X509_check_private_key(cert.get(), key.get()), 1);
  EXPECT_EQ(X509_verify(cert.get(), key.get()), 1);
  EXPECT_EQ(X509_NAME_cmp(X509_get_subject_name(cert.get()), X509_get_issuer_name(cert.get())), 0);
  char name[64] {};
  ASSERT_GT(X509_NAME_get_text_by_NID(X509_get_subject_name(cert.get()), NID_commonName, name, sizeof(name)), 0);
  EXPECT_STREQ(name, "Apollo test host");
  EXPECT_FALSE(crypto::signature(cert).empty());
}
