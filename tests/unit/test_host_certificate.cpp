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
  util::safe_ptr<X509_NAME, X509_NAME_free> expected {X509_NAME_new()};
  ASSERT_NE(expected.get(), nullptr);
  const unsigned char common_name[] = "Apollo test host";
  ASSERT_EQ(X509_NAME_add_entry_by_txt(expected.get(), "CN", MBSTRING_ASC, common_name, -1, -1, 0), 1);
  EXPECT_EQ(X509_NAME_cmp(X509_get_subject_name(cert.get()), expected.get()), 0);
  EXPECT_FALSE(crypto::signature(cert).empty());
}
