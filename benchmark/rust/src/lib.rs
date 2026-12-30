use ext_php_rs::{
    binary::Binary,
    binary_slice::BinarySlice,
    boxed::ZBox,
    builders::{ClassBuilder, ClassProperty},
    convert::{FromZval, IntoZval},
    flags::{ClassFlags, DataType, PropertyFlags},
    prelude::*,
    types::{ZendClassObject, ZendHashTable, ZendStr, Zval},
    zend::ce,
};

#[php_function]
fn bench_call() {}

#[php_function]
fn bench_args(
    number: i64,
    text: BinarySlice<u8>,
    decimal: f64,
    flag: bool,
    optional: Option<i64>,
) -> i64 {
    number
        ^ text.len() as i64
        ^ if decimal > 0.0 { 16 } else { 0 }
        ^ if flag { 32 } else { 0 }
        ^ optional.unwrap_or(64)
}

#[php_function]
fn bench_sum(values: &ZendHashTable) -> i64 {
    values
        .values()
        .filter_map(Zval::long)
        .fold(0, i64::wrapping_add)
}

#[php_function]
fn bench_build(size: i64) -> PhpResult<ZBox<ZendHashTable>> {
    if !(0..=65536).contains(&size) {
        return Err(PhpException::new(
            "size must be between 0 and 65536".into(),
            0,
            ce::value_error(),
        ));
    }
    let mut values = ZendHashTable::with_capacity(size as u32);
    for i in 0..size {
        values.push(i)?;
    }
    Ok(values)
}

#[php_function]
fn bench_invoke(callback: ZendCallable, value: i64) -> PhpResult<Zval> {
    Ok(callback.try_call(vec![&value])?)
}

// Borrow the Zend string so binary keys and cached hashes survive the lookup.
struct LookupKey<'a>(&'a ZendStr);

impl<'a> FromZval<'a> for LookupKey<'a> {
    const TYPE: DataType = DataType::String;

    fn from_zval(value: &'a Zval) -> Option<Self> {
        value.zend_str().map(Self)
    }
}

#[php_function]
fn bench_lookup(values: &ZendHashTable, key: LookupKey) -> Option<i64> {
    values.get(key.0).and_then(Zval::long)
}

// Keep array arginfo and share the original zval without duplicating its table.
struct SharedArray(Zval);

impl FromZval<'_> for SharedArray {
    const TYPE: DataType = DataType::Array;

    fn from_zval(value: &Zval) -> Option<Self> {
        value.array()?;
        Some(Self(value.shallow_clone()))
    }
}

impl IntoZval for SharedArray {
    const TYPE: DataType = DataType::Array;
    const NULLABLE: bool = false;

    fn set_zval(self, value: &mut Zval, _: bool) -> ext_php_rs::error::Result<()> {
        *value = self.0;
        Ok(())
    }
}

#[php_function]
fn bench_identity(values: SharedArray) -> SharedArray {
    values
}

#[php_function]
fn bench_cow(values: &ZendHashTable, replacement: i64) -> PhpResult<ZBox<ZendHashTable>> {
    let mut copy = values.to_owned();
    copy.insert_at_index(0, replacement)?;
    Ok(copy)
}

#[php_function]
fn bench_split(record: BinarySlice<u8>) -> PhpResult<ZBox<ZendHashTable>> {
    let mut fields = ZendHashTable::new();
    for field in record.split(|&byte| byte == b',') {
        let mut value = Zval::new();
        value.set_zend_string(ZendStr::new(field, false));
        fields.push(value)?;
    }
    Ok(fields)
}

#[php_function]
fn bench_upper(text: BinarySlice<u8>) -> Binary<u8> {
    Binary::new(text.to_ascii_uppercase())
}

#[php_function]
fn bench_length(text: BinarySlice<u8>) -> i64 {
    text.len() as i64
}

#[php_class]
#[php(flags = ClassFlags::Final, modifier = point_properties)]
pub struct BenchPoint;

// Use a Zend-managed typed property, so read() measures a PHP property lookup.
fn point_properties(builder: ClassBuilder) -> ClassBuilder {
    builder.typed_property(ClassProperty {
        name: "value".into(),
        flags: PropertyFlags::Public,
        default: Some(Box::new(|| Ok(Zval::from(0)))),
        docs: &[],
        ty: Some(DataType::Long),
        nullable: false,
        readonly: false,
        default_stub: Some("0".into()),
    })
}

#[php_impl]
impl BenchPoint {
    pub fn __construct() -> Self {
        Self
    }

    pub fn read(self_: &ZendClassObject<Self>) -> PhpResult<i64> {
        Ok(self_.std.get_property("value")?)
    }
}

#[php_module]
pub fn get_module(module: ModuleBuilder) -> ModuleBuilder {
    module
        .class::<BenchPoint>()
        .function(wrap_function!(bench_call))
        .function(wrap_function!(bench_args))
        .function(wrap_function!(bench_sum))
        .function(wrap_function!(bench_build))
        .function(wrap_function!(bench_invoke))
        .function(wrap_function!(bench_lookup))
        .function(wrap_function!(bench_identity))
        .function(wrap_function!(bench_cow))
        .function(wrap_function!(bench_split))
        .function(wrap_function!(bench_upper))
        .function(wrap_function!(bench_length))
}
